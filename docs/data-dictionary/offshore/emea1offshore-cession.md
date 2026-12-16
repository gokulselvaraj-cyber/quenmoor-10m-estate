# Emea1Offshore Cession

Underwriting authority limits apply to the emea1offshore cession; amounts above the limit go to a referral queue.
The emea1offshore cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
