#!/bin/bash
####### Input Parameters
sourceCodeDir=/home/xuweibin/basecall/mine/basecall_module_900
installDir=/home/xuweibin/basecall/mine/basecall_module_900/bin

### Compiler
#export BOOST_LIBRARYDIR=/home/xuweibin/workgroup/CPPLib/boost_1_46_1/boost_1_46_1/stage/lib
#export BOOST_ROOT=/home/xuweibin/workgroup/CPPLib/boost_1_46_1/boost_1_46_1
CMAKE="/usr/bin/cmake"
GMAKE="/usr/bin/gmake"
FLAGS="-DBUILD_SHARED_LIBS=ON -DCGATOOLS_IS_PIPELINE=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=$installDir"

### temporary variables
pp=$(pwd)
pnum=20
startTime=$SECONDS
formatedTime=""
buildDir="$(pwd)/tmpbuild"
configLog=$pp/config.log
compileLog=$pp/compileStd.log
compileErr=$pp/compileErr.log
installLog=$pp/gmakeInstall.log

### time estimate
record () {
    startTime=$SECONDS
}

count () {
    costTime=$(($SECONDS - $startTime))
    formatedTime="$((costTime/60)) min $((costTime%60)) sec"
}

output () {
    count
    echo "Cost time: $formatedTime - $(date)"
}

##### Check Dir
if [ ! -e $sourceCodeDir/CMakeLists.txt ]
then
    echo "[ERROR]: No CMakeLists.txt found in SourceCodeDir"
    exit
fi

if [ -e $installDir ]
then
    echo -n "Remove old files in $installDir......  "
    rm -rf $installDir
    echo -e "done.\n"
fi
mkdir -p $installDir

if [ -e $buildDir ]
then
    echo -n "Remove old files in $buildDir......  "
    rm -rf $buildDir
    echo -e "done.\n"
fi
mkdir -p $buildDir

###### Start compile
echo "Start Compile, User: $USER, PID: $$, DATE: $(date)"
echo "=================================================================================="
echo "Dump envirment variables:"

cd $buildDir
echo -e "Change PWD to $buildDir\n"

record
echo "[CMAKE]: Run cmake to generate MakeFile - $(date)"
echo "[RunCommand]: $CMAKE $FLAGS $sourceCodeDir &>$configLog"
$CMAKE $FLAGS $sourceCodeDir 2>&1 |tee $configLog
if [ $? == 0 ]
then
    echo -n "[CMAKE]: Generate MakeFile Finished.  "
    output
    echo -e "Please find log in $configLog\n"
else
    echo -e "[CMAKE]: Error happened.\nTail of log:\n$(tail $configLog)\n Please find $configLog for detail."
    exit
fi

record
echo "[GMAKE]: Run gmake to compile codes - $(date)"
echo "[RunCommand]: $GMAKE -j $pnum >$compileLog 2>$compileErr"
$GMAKE -j $pnum 2>$compileErr |tee $compileLog 
if [ $? == 0 ]
then
    echo -n "[GMAKE]: Compile Finished.  "
    output
    echo -e "Please find log in $compileLog and $compileErr\n"
else
    echo -e "[GMAKE]: Error happened.\nTail of log:\n$(tail $compileErr)\n Please find $compileErr for detail."
    exit
fi

record
echo "[GMAKE]: Install the binary files - $(date)"
echo "[RunCommand]: $GMAKE install &>$installLog"
$GMAKE install 2>&1 |tee $installLog
if [ $? == 0 ]
then
    echo "[GMAKE]: Install finsihed."
    output
    echo "Please find log in $installLog"
else
    echo -e "[GMAKE]: Error happened.\nTail of log:\n$(tail $installLog)\n Please find $installLog for detail."
fi

################## God's in his heaven, All's right with the world. ##################
