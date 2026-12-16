# Baltic Transit Referral

The baltic transit referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic transit referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Claims team.
