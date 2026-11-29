SET NOCOUNT ON;
UPDATE dbo.GuildUniformCount SET ContractCount=5 WHERE GuildID=4;
DECLARE @cols nvarchar(max) = N'UniformID,GuildID,UniformState,IsFree,RegistrationTime,LastStateUpdateTime,UniformName';
DECLARE @i int = 1;
WHILE @i <= 28 BEGIN
  SET @cols = @cols + ',BaseParam' + CAST(@i AS nvarchar(4));
  SET @i = @i + 1;
END
SET @i = 1;
WHILE @i <= 28 BEGIN
  SET @cols = @cols + ',UniformParam' + CAST(@i AS nvarchar(4));
  SET @i = @i + 1;
END
SET @i = 1;
WHILE @i <= 28 BEGIN
  SET @cols = @cols + ',UniformRecipeID' + CAST(@i AS nvarchar(4));
  SET @i = @i + 1;
END
DECLARE @vals nvarchar(max) = N'777,4,1,0,GETDATE(),GETDATE(),N''probe''';
SET @i = 1;
WHILE @i <= 84 BEGIN
  SET @vals = @vals + ',0';
  SET @i = @i + 1;
END
SET IDENTITY_INSERT dbo.GuildUniform ON;
DECLARE @stmt nvarchar(max) = N'INSERT INTO dbo.GuildUniform (' + @cols + N') VALUES (' + @vals + N')';
EXEC sp_executesql @stmt;
SET IDENTITY_INSERT dbo.GuildUniform OFF;
SELECT COUNT(*) AS inserted FROM dbo.GuildUniform WHERE UniformID=777;
