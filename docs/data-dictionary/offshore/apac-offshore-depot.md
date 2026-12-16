# Apac Offshore Depot

Every change to a apac offshore depot is written to the audit table with the user id and a timestamp.
The apac offshore depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| created by | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Reinsurance team.
