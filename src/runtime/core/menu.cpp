#include "menu.h"
#include "widgets.h"
#include "engine.h"
#include "xmlnode.h"

MenuScene::MenuScene() : background(0), foreground(0), clouds(0)
{
    for (unsigned int i = 0; i < 4; ++i)
        buttons[i] = 0;
}

void MenuScene::ReleaseCloudSprites(unsigned int first)
{
    Array<NodeBase*>& pending = g_pUserInterface->pendingDeletion;
    while (pending.count > first)
    {
        NodeBase* node = pending.data[--pending.count];
        delete static_cast<NodeSprite*>(node);
    }
}

MenuScene::~MenuScene()
{
    if (clouds)
    {
        unsigned int first = g_pUserInterface->pendingDeletion.count;
        delete clouds;
        ReleaseCloudSprites(first);
    }
    for (unsigned int i = 0; i < 4; ++i)
        delete buttons[i];
    delete foreground;
    delete background;
}

bool MenuScene::Load()
{
    if (!g_pXmlManager || root.children.count)
        return false;
    const XmlNode* document = g_pXmlManager->GetXml(L"UI\\PurblePlace\\PurblePlaceManager.xml");
    if (!document)
        return false;

    const wchar_t* names[] = {L"BuildAPurbleButton", L"ComfyCakesButton", L"ConcentrationButton", L"ExitButton"};
    for (unsigned int i = 0; i < document->GetChildCount(); ++i)
    {
        const XmlNode* child = document->GetChild(i);
        if (child->MatchName(L"Background"))
        {
            if (!background)
                background = PurblePlaceUILoader::LoadBackground(child, &root);
        }
        else if (child->MatchName(L"NodeSprite") || child->MatchName(L"NodeButton"))
        {
            wchar_t* name = child->XPathAttributeSearchSingle(L"/@Name");
            if (!name)
                return false;
            if (child->MatchName(L"NodeSprite"))
            {
                if (!foreground && !wcscmp(name, L"Foreground"))
                    foreground = PurblePlaceUILoader::LoadGraphic(child, &root, 0);
            }
            else
            {
                for (unsigned int button = 0; button < 4; ++button)
                {
                    if (!buttons[button] && !wcscmp(name, names[button]))
                        buttons[button] = PurblePlaceUILoader::LoadButton(child, &root);
                }
            }
            delete[] name;
        }
    }
    if (!background || !foreground || !buttons[0] || !buttons[1] || !buttons[2] || !buttons[3])
        return false;

    const XmlNode* movie = g_pXmlManager->GetXml(L"UI\\PurblePlace\\CloudsMovie.xml");
    if (!movie)
        return false;
    cloudsContainer.parent = background;
    background->children.Add(&cloudsContainer);
    clouds = new PurblePlaceMovie;
    unsigned int first = g_pUserInterface->pendingDeletion.count;
    bool loaded = clouds->InitFromXml(movie, &cloudsContainer, false);
    ReleaseCloudSprites(first);
    if (!loaded)
        return false;
    clouds->ResetAndHide();
    clouds->SetPlaying(false);
    clouds->Show();
    clouds->SetLooping(false);
    cloudsContainer.SetPosition(-390, -300);
    for (unsigned int i = 0; i < clouds->instances.count; ++i)
        clouds->instances.data[i]->node->SetClipping(true);
    return true;
}
