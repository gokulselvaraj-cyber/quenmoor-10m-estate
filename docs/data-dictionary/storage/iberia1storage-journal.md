# Iberia1Storage Journal

The iberia1storage journal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
