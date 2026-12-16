# Apac Offshore Clause

Underwriting authority limits apply to the apac offshore clause; amounts above the limit go to a referral queue.
The apac offshore clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| container count | int | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
