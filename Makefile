compile_commands.json: Dockerfile work/romm-vita-skeleton
	docker build \
		--tag vita-romm-builder:local \
		--target compile_commands.json \
		--output=. \
		.
vita_romm.vpk: Dockerfile work/romm-vita-skeleton/src/*
	docker build \
		--tag vita-romm-builder:local \
		--target vita_romm.vpk \
		--output=. \
		.

deploy: Dockerfile work/romm-vita-skeleton
	docker build \
		--tag vita-romm-builder:local \
		--target deploy \
		--build-arg VITA_IP=$${VITA_IP} \
		.
