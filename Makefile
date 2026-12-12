compile_commands.json: Dockerfile work/romm-vita-skeleton
	docker build \
		--target compile_commands.json \
		--output=. \
		.
vita_romm.vpk: Dockerfile work/romm-vita-skeleton
	docker build \
		--target vita_romm.vpk \
		--output=. \
		.

deploy: Dockerfile work/romm-vita-skeleton
	docker build \
		--target deploy \
		--build-arg VITA_IP=$${VITA_IP} \
		.
