# Apac Inland Shipment

The apac inland shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac inland shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| container count | int | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
