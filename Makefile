compile_commands.json: Dockerfile src/*
	docker build \
		--tag vita-romm-builder:local \
		--target compile_commands.json \
		--output=. \
		.
vita_romm.vpk: Dockerfile src/*
	docker build \
		--tag vita-romm-builder:local \
		--target vita_romm.vpk \
		--output=. \
		.

deploy: Dockerfile src/* CMakeLists.txt
	docker build \
		--tag vita-romm-builder:local \
		--target deploy \
		--build-arg VITA_IP=$${VITA_IP} \
		.
