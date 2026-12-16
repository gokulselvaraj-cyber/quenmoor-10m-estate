# Amer1Project Shipment

Finance reconciles the amer1project shipment totals against the ledger at the end of each period.
The amer1project shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
