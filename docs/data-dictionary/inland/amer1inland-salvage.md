# Amer1Inland Salvage

Every change to a amer1inland salvage is written to the audit table with the user id and a timestamp.
The amer1inland salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| priority | int | 3 |
| port of loading | str | 5 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
