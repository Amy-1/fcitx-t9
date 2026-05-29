#!/bin/bash

TOPDIR=`pwd`
SRC=$TOPDIR/../src
BUILD=$TOPDIR/../build
BIN=$TOPDIR/../fcitx-packs-bin
BINALL=$TOPDIR/../fcitx-allbin
ARCHITECTURE=`cat $SRC/../README | grep 'Architecture' | awk -F '=' '{print $2}'`


# some paths
DESTDIR_PREFIX=${BIN}
DESTDIR_SUFFIX=devel.bin.$ARCHITECTURE
LIGHTDE_DEVELS=${BINALL}

TARBALL_EXTRACMAKE=extra-cmake-modules-5.44.0
TARBALL_FCITX=fcitx-4.2.9.8
TARBALL_FCITXDICT=fcitx-4.2.9.8_dict
TARBALL_FCITX_CFGTOOL=fcitx-configtool-0.4.9
TARBALL_FCITX_QT5=fcitx-qt5-1.2.4


V=$TARBALL_FCITX
PACKLIST=.${V}_packlist.txt

cd $BUILD

#################################################


cd $TARBALL_EXTRACMAKE || exit 0
export PATH=/usr/local/Qt-5.6.3/bin:$PATH
#make clean
echo  ${TARBALL_EXTRACMAKE} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD

################################################


cd $TARBALL_FCITX || exit 0
export PATH=/usr/local/Trolltech/Qt-4.8.3/bin:$PATH
make clean
echo  ${TARBALL_FCITX} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD

#################################################

cd $TARBALL_FCITX_CFGTOOL || exit 0
make clean
echo  ${TARBALL_FCITX_CFGTOOL} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD

#################################################

cd $TARBALL_FCITX_QT5 || exit 0
export PATH=/usr/local/Qt-5.6.3/bin:$PATH
make clean
echo  ${TARBALL_FCITX_QT5} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD

cp ../src/data/pinyin.tar.gz ./fcitx-4.2.9.8/src/im/pinyin/data/pinyin.tar.gz
cp ../src/data/table.tar.gz ./fcitx-4.2.9.8/src/im/table/data/table.tar.gz
cp ../src/data/py_stroke-20121124.tar.gz ./fcitx-4.2.9.8/src/module/pinyin-enhance/data/py_stroke-20121124.tar.gz
cp ../src/data/py_table-20121124.tar.gz  ./fcitx-4.2.9.8/src/module/pinyin-enhance/data/py_table-20121124.tar.gz
cp ../src/data/en_dict-20121020.tar.gz ./fcitx-4.2.9.8/src/module/spell/dict/en_dict-20121020.tar.gz