#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010684e6
void CardBacks::Init(unsigned int index)
{
    root = g_pXmlManager->GetXml(L"UI\\Concentration\\CardBacks.xml");
    const XmlNode* child = root->GetChild(index);
    child->GetXmlString(buttonPath, 0x80u, L"/buttonpath");
    child->GetXmlString(animPath, 0x80u, L"/animpath");
    child->GetXmlString(imagePath, 0x80u, L"/imagepath");
    child->GetXmlString(jarPath, 0x80u, L"/jarpath");
    child->GetXmlString(moviePath, 0x80u, L"/moviepath");
    child->GetXmlString(progPath, 0x80u, L"/progpath");
    child->GetXmlString(desc, 0x80u, L"/desc");
}
