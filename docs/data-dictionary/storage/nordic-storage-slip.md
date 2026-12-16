# Nordic Storage Slip

Every change to a nordic storage slip is written to the audit table with the user id and a timestamp.
The nordic storage slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 16 |
| priority | int | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| effective date | date | 8 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Finance team.
