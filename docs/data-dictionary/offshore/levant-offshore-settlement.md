# Levant Offshore Settlement

The levant offshore settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant offshore settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Underwriting team.
