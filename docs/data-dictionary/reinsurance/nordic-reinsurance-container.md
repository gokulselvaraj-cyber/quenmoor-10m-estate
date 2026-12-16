# Nordic Reinsurance Container

The nordic reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic reinsurance container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 10 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Finance team.
