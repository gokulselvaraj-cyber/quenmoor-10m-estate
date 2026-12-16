# Nordic Broker Deductible

The nordic broker deductible is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic broker deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Finance team.
