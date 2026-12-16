# Baltic1Liability Clause

Underwriting authority limits apply to the baltic1liability clause; amounts above the limit go to a referral queue.
The baltic1liability clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Claims team.
