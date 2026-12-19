# global args
ARG user=user
ARG homedir=/home/${user}
ARG nprocs=4

# keep this tag in step with the {container} of .github/workflows/clang-format.yaml,
# so the editor and CI format with the same default {clang-format}
FROM ubuntu:26.04

# to avoid user interaction with tzdata asking for timezone
ARG DEBIAN_FRONTEND=noninteractive

#
ARG user
ARG homedir
ARG nprocs

# environment
# colorize the terminal
ENV TERM=xterm-256color
# openmpi
ENV OMPI_ALLOW_RUN_AS_ROOT=1
ENV OMPI_ALLOW_RUN_AS_ROOT_CONFIRM=1
ENV OMPI_MCA_rmaps_base_oversubscribe=1

# get the latest
RUN apt-get update && \
    apt-get dist-upgrade -y && \
    rm -rf /var/lib/apt/lists/*

# install multipurpose packages
RUN apt-get update && \
    apt-get install -y \
        bash-completion \
        clang-format \
        cmake-curses-gui \
        gh \
        git \
        make \
        sudo \
        vim && \
    rm -rf /var/lib/apt/lists/*

# install locales and set the default locale to en_US.UTF-8
RUN apt-get update && \
    apt-get install -y --no-install-recommends locales && \
    locale-gen en_US.UTF-8 && \
    update-locale LANG=en_US.UTF-8 LC_ALL=en_US.UTF-8 && \
    rm -rf /var/lib/apt/lists/*

ENV LANG=en_US.UTF-8
ENV LANGUAGE=en_US:en
ENV LC_ALL=en_US.UTF-8

# install mito dependencies
RUN apt-get update && \
    apt-get install -y \
        libbenchmark-dev \
        libgtest-dev \
        libmetis-dev \
        libopenmpi-dev \
        libpython3-dev \
        petsc-dev \
        python3-pytest \
        valgrind && \
    apt-get install -y --no-install-recommends libvtk9-dev && \
    rm -rf /var/lib/apt/lists/*

# install pyre dependencies
RUN apt-get update && \
    apt-get install -y \
        pybind11-dev \
        python3-numpy && \
    rm -rf /var/lib/apt/lists/*

# install gcc-15 and g++-15
RUN apt-get update && \
    apt-get install -y \
        g++-15 \
        gcc-15 && \
    rm -rf /var/lib/apt/lists/*
RUN update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-15 100
RUN update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-15 100

# install pyre
WORKDIR ${homedir}
RUN git clone https://github.com/pyre/pyre \
    && cd pyre \
    && git checkout tensor \
    && mkdir build \
    && cd build \
    && cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local/pyre .. \
    && make -j ${nprocs} \
    && make install \
    && cd .. \
    && rm -rf build

# setup {user} user
ARG uid=1000
ARG gid=1000
ENV USER=${user}
ENV HOME=${homedir}
RUN if id ubuntu >/dev/null 2>&1; then userdel -r ubuntu; fi \
    && groupadd --gid ${gid} ${user} \
    && useradd -s /bin/bash --uid ${uid} --gid ${gid} --create-home --home-dir $HOME $USER \
    && usermod -aG sudo $USER \
    && chown -R $USER:$USER $HOME
RUN echo "$USER:password" | chpasswd
# copy the bashrc
COPY --chown=${user}:${user} bashrc .bashrc

# default user and work directory when running the container
USER ${user}
WORKDIR ${homedir}
# remove annoying message on how to run a sudo command
RUN touch ~/.sudo_as_admin_successful
# configure git
RUN git config --global pull.ff only
RUN git config --global core.autocrlf input
RUN git config --global core.editor "code --wait"
RUN git config --global diff.tool default-difftool
RUN git config --global difftool.default-difftool.cmd 'code --wait --diff $LOCAL $REMOTE'

# end of file
