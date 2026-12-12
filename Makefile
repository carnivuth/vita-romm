compile_commands.json: Dockerfile
	docker build \
		--target compile_commands.json \
		--output=. \
		.
vita_romm.vpk: Dockerfile
	docker build \
		--target vita_romm.vpk \
		--output=. \
		.


