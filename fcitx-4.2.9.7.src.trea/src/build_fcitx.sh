#!/bin/bash


TOPDIR=`pwd`
SRC=$TOPDIR/../src
BUILD=$TOPDIR/../build
BIN=$TOPDIR/../fcitx-packs-bin
BINALL=$TOPDIR/../fcitx-allbin
ARCHITECTURE=`cat $SRC/../README | grep 'Architecture' | awk -F '=' '{print $2}'`


# make jobs
PARRAEL_JOBNUM=4

mkdir -p $BUILD
mkdir -p $BIN
mkdir -p $BINALL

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
if [ ! -e ${TARBALL_EXTRACMAKE}.ok ] ;then
echo -e "\n\n\n\n\n\n\n\nBuilding $TARBALL_EXTRACMAKE\n"
if [ ! -e ${TARBALL_EXTRACMAKE}.unpack ];then
#tar -xvf $SRC/$TARBALL_EXTRACMAKE.tar.xz  || exit 0
touch  ${TARBALL_EXTRACMAKE}.unpack
fi

cd $TARBALL_EXTRACMAKE || exit 0
export PATH=/usr/local/Qt-5.6.3/bin:$PATH
cmake . -DCMAKE_INSTALL_PREFIX=/usr
make -j$PARRAEL_JOBNUM || exit 0
make install DESTDIR=$DESTDIR_PREFIX/$TARBALL_EXTRACMAKE.$DESTDIR_SUFFIX
make install DESTDIR=$LIGHTDE_DEVELS
make install
echo  ${TARBALL_EXTRACMAKE} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD
touch  ${TARBALL_EXTRACMAKE}.ok
fi


#################################################
if [ ! -e ${TARBALL_FCITX}.ok ] ;then
echo -e "\n\n\n\n\n\n\n\nBuilding $TARBALL_FCITX\n"
if [ ! -e ${TARBALL_FCITX}.unpack ];then
#tar -xvf $SRC/$TARBALL_FCITX.tar.xz  || exit 0
#tar -xvf $SRC/$TARBALL_FCITXDICT.tar.xz  || exit 0
touch  ${TARBALL_FCITX}.unpack
fi

cd $TARBALL_FCITX || exit 0
export PATH=/usr/local/Trolltech/Qt-4.8.3/bin:$PATH
cmake . -DCMAKE_INSTALL_PREFIX=/usr -DENABLE_GTK3_IM_MODULE=ON
make -j$PARRAEL_JOBNUM || exit 0
make install DESTDIR=$DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX
make install DESTDIR=$LIGHTDE_DEVELS
make install
echo  ${TARBALL_FCITX} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD
touch  ${TARBALL_FCITX}.ok
fi

#################################################
if [ ! -e ${TARBALL_FCITX_CFGTOOL}.ok ] ;then
echo -e "\n\n\n\n\n\n\n\nBuilding $TARBALL_FCITX_CFGTOOL\n"
if [ ! -e ${TARBALL_FCITX_CFGTOOL}.unpack ];then
#tar -xvf $SRC/$TARBALL_FCITX_CFGTOOL.tar.xz  || exit 0
touch  ${TARBALL_FCITX_CFGTOOL}.unpack
fi

cd $TARBALL_FCITX_CFGTOOL || exit 0
cmake . -DCMAKE_INSTALL_PREFIX=/usr -DENABLE_GTK2=ON -DENABLE_GTK3=ON
make -j$PARRAEL_JOBNUM || exit 0
make install DESTDIR=$DESTDIR_PREFIX/$TARBALL_FCITX_CFGTOOL.$DESTDIR_SUFFIX
make install DESTDIR=$LIGHTDE_DEVELS
make install
echo  ${TARBALL_FCITX_CFGTOOL} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD
touch  ${TARBALL_FCITX_CFGTOOL}.ok
fi

#################################################
if [ ! -e ${TARBALL_FCITX_QT5}.ok ] ;then
echo -e "\n\n\n\n\n\n\n\nBuilding $TARBALL_FCITX_QT5\n"
if [ ! -e ${TARBALL_FCITX_QT5}.unpack ];then
#tar -xvf $SRC/$TARBALL_FCITX_QT5.tar.xz  || exit 0
touch  ${TARBALL_FCITX_QT5}.unpack
fi

cd $TARBALL_FCITX_QT5 || exit 0
export PATH=/usr/local/Qt-5.6.3/bin:$PATH
cmake . -DCMAKE_INSTALL_PREFIX=/usr
make -j$PARRAEL_JOBNUM || exit 0
make install DESTDIR=$DESTDIR_PREFIX/$TARBALL_FCITX_QT5.$DESTDIR_SUFFIX
make install DESTDIR=$LIGHTDE_DEVELS
make install
echo  ${TARBALL_FCITX_QT5} >>$LIGHTDE_DEVELS/$PACKLIST
cd $BUILD
touch  ${TARBALL_FCITX_QT5}.ok
fi


#environment varibles

touch /etc/profile.d/fcitx.sh
chmod +x /etc/profile.d/fcitx.sh
echo "export GTK_IM_MODULE=fcitx"  >> /etc/profile.d/fcitx.sh
echo "export QT_IM_MODULE=fcitx"  >> /etc/profile.d/fcitx.sh
echo "export XMODIFIERS=@im=fcitx" >> /etc/profile.d/fcitx.sh
source /etc/profile
mkdir -p $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/etc/profile.d
mkdir -p $LIGHTDE_DEVELS/etc/profile.d
cp /etc/profile.d/fcitx.sh $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/etc/profile.d
cp /etc/profile.d/fcitx.sh $LIGHTDE_DEVELS/etc/profile.d

#auto startup
mkdir -p $LIGHTDE_DEVELS/etc/xdg/autostart/
mkdir -p $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/etc/xdg/autostart/
cp $LIGHTDE_DEVELS/usr/etc/xdg/autostart/fcitx-autostart.desktop /etc/xdg/autostart/
cp $LIGHTDE_DEVELS/usr/etc/xdg/autostart/fcitx-autostart.desktop $LIGHTDE_DEVELS/etc/xdg/autostart/
cp $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/usr/etc/xdg/autostart/fcitx-autostart.desktop $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/etc/xdg/autostart/fcitx-autostart.desktop 

#gtk im-module cache
gtk-query-immodules-2.0 --update-cache
gtk-query-immodules-3.0 --update-cache
cp /usr/lib/gtk-2.0/2.10.0/immodules.cache $LIGHTDE_DEVELS/usr/lib/gtk-2.0/2.10.0/
cp /usr/lib/gtk-3.0/3.0.0/immodules.cache $LIGHTDE_DEVELS/usr/lib/gtk-3.0/3.0.0/
cp /usr/lib/gtk-2.0/2.10.0/immodules.cache $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/usr/lib/gtk-2.0/2.10.0/
cp /usr/lib/gtk-3.0/3.0.0/immodules.cache $DESTDIR_PREFIX/$TARBALL_FCITX.$DESTDIR_SUFFIX/usr/lib/gtk-3.0/3.0.0/
 

#make archive
cd ${BINALL}
tar -zcvf ../${V}.allbin.$ARCHITECTURE.tar.gz * $PACKLIST
cd ${BIN}
tar -zcvf ../${V}.packs.$ARCHITECTURE.tar.gz *
exit  0


