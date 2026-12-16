# Iberia1Storage Settlement

The iberia1storage settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1storage settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| line count | int | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
