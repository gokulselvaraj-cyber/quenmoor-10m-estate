# Baltic1Fleet Route

Underwriting authority limits apply to the baltic1fleet route; amounts above the limit go to a referral queue.
The baltic1fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| line count | int | 5 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Claims team.
