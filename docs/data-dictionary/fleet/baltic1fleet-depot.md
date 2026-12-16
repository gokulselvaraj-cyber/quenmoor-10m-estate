# Baltic1Fleet Depot

Every change to a baltic1fleet depot is written to the audit table with the user id and a timestamp.
The baltic1fleet depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
