import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
tables = ["WeaponProperty", "CostumeProperty", "AccessoryProperty", "GemProperty",
          "GroceryProperty", "QuestProperty", "QuestList", "EffectProperty",
          "RecycleTimeProperty", "DiscoveryArea", "ActivatedTeleport", "ClientOption",
          "SummonedProperty", "ExtraCreatureProperty", "ContentQuotaProperty",
          "SkillPage", "AcquiredSkill1", "AcquiredSkill2", "RandomStore",
          "RaidDungeonBindProperty", "RaidDungeonUnbindProperty"]
for t in tables:
    r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT COUNT(*) FROM dbo.%s "
                              "WHERE pcid=171 AND data_id=90192" % t],
                       capture_output=True, text=True)
    n = r.stdout.strip().splitlines()[0].strip() if r.stdout.strip() else "?"
    if n not in ("0", "?"):
        print(t, n)
