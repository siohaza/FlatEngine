#include "managers.h"
#include "animationmgr.h"
#include "dxut.h"
#include "chess_globals.h"

// FUNCTION: CHESS 0x010301c2
void __stdcall InitAssets()
{
    double startTime = DXUTGetGlobalTimer()->GetAbsoluteTimeIgnoreStop();
    {
        Str texture(L"Media\\BoardMarble.dds");
        Str technique(L"TBoard");
        Str mesh(L"ChessBoard.x");
        Str object(L"ChessBoard");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\ChessTrim.dds");
        Str technique(L"TTrim");
        Str mesh(L"ChessTrim.x");
        Str object(L"ChessTrim");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\TableMarble.dds");
        Str technique(L"TTable");
        Str mesh(L"ChessTable.x");
        Str object(L"ChessTable");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassLight.dds");
        Str technique(L"TWhite");
        Str mesh(L"Pawn.x");
        Str object(L"WhitePawn");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassLight.dds");
        Str technique(L"TWhite");
        Str mesh(L"Knight.x");
        Str object(L"WhiteKnight");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassLight.dds");
        Str technique(L"TWhite");
        Str mesh(L"Bishop.x");
        Str object(L"WhiteBishop");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassLight.dds");
        Str technique(L"TWhite");
        Str mesh(L"Rook.x");
        Str object(L"WhiteRook");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassLight.dds");
        Str technique(L"TWhite");
        Str mesh(L"Queen.x");
        Str object(L"WhiteQueen");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassLight.dds");
        Str technique(L"TWhite");
        Str mesh(L"King.x");
        Str object(L"WhiteKing");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassDark.dds");
        Str technique(L"TBlack");
        Str mesh(L"Pawn.x");
        Str object(L"BlackPawn");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassDark.dds");
        Str technique(L"TBlack");
        Str mesh(L"Knight.x");
        Str object(L"BlackKnight");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassDark.dds");
        Str technique(L"TBlack");
        Str mesh(L"Bishop.x");
        Str object(L"BlackBishop");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassDark.dds");
        Str technique(L"TBlack");
        Str mesh(L"Rook.x");
        Str object(L"BlackRook");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassDark.dds");
        Str technique(L"TBlack");
        Str mesh(L"Queen.x");
        Str object(L"BlackQueen");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str texture(L"Media\\GlassDark.dds");
        Str technique(L"TBlack");
        Str mesh(L"King.x");
        Str object(L"BlackKing");
        g_MeshMgr.AddObject(object, mesh, technique, texture);
    }
    {
        Str fileName(L"Media\\Animations\\OneByZero.can");
        Str animationName(L"OneByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 1);
    }
    {
        Str fileName(L"Media\\Animations\\TwoByZero.can");
        Str animationName(L"TwoByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 2);
    }
    {
        Str fileName(L"Media\\Animations\\ThreeByZero.can");
        Str animationName(L"ThreeByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 3);
    }
    {
        Str fileName(L"Media\\Animations\\FourByZero.can");
        Str animationName(L"FourByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 4);
    }
    {
        Str fileName(L"Media\\Animations\\FiveByZero.can");
        Str animationName(L"FiveByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 5);
    }
    {
        Str fileName(L"Media\\Animations\\SixByZero.can");
        Str animationName(L"SixByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 6);
    }
    {
        Str fileName(L"Media\\Animations\\SevenByZero.can");
        Str animationName(L"SevenByZero");
        g_AnimationMgr.AddAnimation(animationName, fileName, 0, 7);
    }
    {
        Str fileName(L"Media\\Animations\\OneByOne.can");
        Str animationName(L"OneByOne");
        g_AnimationMgr.AddAnimation(animationName, fileName, 1, 1);
    }
    {
        Str fileName(L"Media\\Animations\\TwoByTwo.can");
        Str animationName(L"TwoByTwo");
        g_AnimationMgr.AddAnimation(animationName, fileName, 2, 2);
    }
    {
        Str fileName(L"Media\\Animations\\ThreeByThree.can");
        Str animationName(L"ThreeByThree");
        g_AnimationMgr.AddAnimation(animationName, fileName, 3, 3);
    }
    {
        Str fileName(L"Media\\Animations\\FourByFour.can");
        Str animationName(L"FourByFour");
        g_AnimationMgr.AddAnimation(animationName, fileName, 4, 4);
    }
    {
        Str fileName(L"Media\\Animations\\FiveByFive.can");
        Str animationName(L"FiveByFive");
        g_AnimationMgr.AddAnimation(animationName, fileName, 5, 5);
    }
    {
        Str fileName(L"Media\\Animations\\SixBySix.can");
        Str animationName(L"SixBySix");
        g_AnimationMgr.AddAnimation(animationName, fileName, 6, 6);
    }
    {
        Str fileName(L"Media\\Animations\\SevenBySeven.can");
        Str animationName(L"SevenBySeven");
        g_AnimationMgr.AddAnimation(animationName, fileName, 7, 7);
    }
    {
        Str fileName(L"Media\\Animations\\TwoByOne.can");
        Str animationName(L"TwoByOne");
        g_AnimationMgr.AddAnimation(animationName, fileName, 1, 2);
    }
    {
        Str fileName(L"Media\\TablePorcelain.dds");
        Str sheetName(L"TablePorcelain");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\TableMarble.dds");
        Str sheetName(L"TableMarble");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\TableWood.dds");
        Str sheetName(L"TableWood");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\ChessTrim.dds");
        Str sheetName(L"ChessTrim");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\BoardPorcelain.dds");
        Str sheetName(L"BoardPorcelain");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\BoardMarble.dds");
        Str sheetName(L"BoardMarble");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\BoardWood.dds");
        Str sheetName(L"BoardWood");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Shadow.dds");
        Str sheetName(L"Shadow");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Action.dds");
        Str sheetName(L"Action");
        g_DecalMgr.AddSheet(sheetName, fileName, 0, 0);
    }
    {
        Str sheetName(L"Action");
        Str sectionName(L"SelectedSquare");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.0, 0.5, 0.5);
    }
    {
        Str sheetName(L"Action");
        Str sectionName(L"PassiveMove");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.5, 0.0, 1.0, 0.5);
    }
    {
        Str sheetName(L"Action");
        Str sectionName(L"CaptureMove");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.5, 0.5, 1.0);
    }
    {
        Str sheetName(L"Action");
        Str sectionName(L"SpecialMove");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.5, 0.5, 1.0, 1.0);
    }
    {
        Str fileName(L"Media\\Decals\\LastMoveSource.dds");
        Str sheetName(L"LastMoveSource");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\Decals\\LastMoveTarget.dds");
        Str sheetName(L"LastMoveTarget");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Check.dds");
        Str sheetName(L"Check");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Select.dds");
        Str sheetName(L"Select");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 0, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Flat.dds");
        Str sheetName(L"Flat");
        g_DecalMgr.AddSheet(sheetName, fileName, 0, 0);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"WhitePawn");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.0, 0.25, 0.25);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"WhiteKnight");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.25, 0.0, 0.5, 0.25);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"WhiteBishop");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.5, 0.0, 0.75, 0.25);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"WhiteRook");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.75, 0.0, 1.0, 0.25);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"WhiteQueen");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.25, 0.25, 0.5);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"WhiteKing");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.25, 0.25, 0.5, 0.5);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"BlackPawn");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.5, 0.25, 0.75, 0.5);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"BlackKnight");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.75, 0.25, 1.0, 0.5);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"BlackBishop");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.5, 0.25, 0.75);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"BlackRook");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.25, 0.5, 0.5, 0.75);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"BlackQueen");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.5, 0.5, 0.75, 0.75);
    }
    {
        Str sheetName(L"Flat");
        Str sectionName(L"BlackKing");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.75, 0.5, 1.0, 0.75);
    }
    {
        Str fileName(L"Media\\Decals\\Thinky0.dds");
        Str sheetName(L"Thinky0");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Thinky1.dds");
        Str sheetName(L"Thinky1");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Thinky2.dds");
        Str sheetName(L"Thinky2");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Thinky3.dds");
        Str sheetName(L"Thinky3");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Thinky4.dds");
        Str sheetName(L"Thinky4");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\Thinky5.dds");
        Str sheetName(L"Thinky5");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipBlueTop.dds");
        Str sheetName(L"TipBlueTop");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipBlueMiddle.dds");
        Str sheetName(L"TipBlueMiddle");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipBlueBottom.dds");
        Str sheetName(L"TipBlueBottom");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipRedTop.dds");
        Str sheetName(L"TipRedTop");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipRedMiddle.dds");
        Str sheetName(L"TipRedMiddle");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipRedBottom.dds");
        Str sheetName(L"TipRedBottom");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    {
        Str fileName(L"Media\\Decals\\TipMisc.dds");
        Str sheetName(L"TipMisc");
        g_DecalMgr.AddSheet(sheetName, fileName, 1, 1);
    }
    {
        Str sheetName(L"TipMisc");
        Str sectionName(L"TipCloseUp");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.0, 0.5, 0.25);
    }
    {
        Str sheetName(L"TipMisc");
        Str sectionName(L"TipCloseOver");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.5, 0.0, 1.0, 0.25);
    }
    {
        Str sheetName(L"TipMisc");
        Str sectionName(L"TipCloseDown");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.25, 0.5, 0.5);
    }
    {
        Str sheetName(L"TipMisc");
        Str sectionName(L"TipInfo");
        g_DecalMgr.AddSection(sectionName, sheetName, 0.0, 0.5, 1.0, 1.0);
    }
    {
        Str fileName(L"Media\\BackMarble.dds");
        Str sheetName(L"Background");
        g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
    }
    if (DXUTGetOverrideMediaCenter())
    {
        {
            Str fileName(L"Media\\Decals\\MediaCenterShort.dds");
            Str sheetName(L"MediaCenterShort");
            g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
        }
        {
            Str fileName(L"Media\\Decals\\MediaCenterLong.dds");
            Str sheetName(L"MediaCenterLong");
            g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
        }
        {
            Str fileName(L"Media\\Decals\\MediaCenterShortNoFocus.dds");
            Str sheetName(L"MediaCenterShortNoFocus");
            g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
        }
        {
            Str fileName(L"Media\\Decals\\MediaCenterLongNoFocus.dds");
            Str sheetName(L"MediaCenterLongNoFocus");
            g_DecalMgr.AddSectionAndSheet(sheetName, fileName, 1, 0);
        }
    }
    float elapsed = DXUTGetGlobalTimer()->GetAbsoluteTimeIgnoreStop() - startTime;
    DebugLog(L"InitAssets finished in %f seconds.\n", elapsed);
}
