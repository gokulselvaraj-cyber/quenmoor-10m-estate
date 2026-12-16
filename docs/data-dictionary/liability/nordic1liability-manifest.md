# Nordic1Liability Manifest

The nordic1liability manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1liability manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| created by | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Finance team.
