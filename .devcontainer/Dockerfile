# Starting point
FROM ubiliteit/ubilite_docker_base

# create same host user: with 123456 as password
ARG USERNAME
RUN useradd -ms /bin/bash $USERNAME
RUN echo $USERNAME:123456 | chpasswd
RUN usermod -aG sudo $USERNAME
RUN usermod -aG dialout $USERNAME
# For arch based Linux (tty permission)
RUN usermod -aG uucp $USERNAME

# use root
USER root

# Install git autocomplete (file already in base image)
RUN echo "source /etc/bash_completion.d/git-completion.bash" >> /home/$USERNAME/.bashrc

# More bash functions and git branch prompt (file already in base image)
RUN echo "source /etc/bash_completion.d/bash_additions" >> /home/$USERNAME/.bashrc

# Additional custom bash
COPY custom-bash-addition[s] /etc/bash_completion.d/
RUN if [ -f /etc/bash_completion.d/custom-bash-additions ]; then \
      echo "source /etc/bash_completion.d/custom-bash-additions" >> /home/$USERNAME/.bashrc; \
    fi

# Expose the port on which the GDB server will run
EXPOSE 1234

# Start the GDB server automatically when the container starts
CMD ["gdbserver", ":1234", "--attach", "0.0.0.0:1234"]