# Levant Storage Shipment

Finance reconciles the levant storage shipment totals against the ledger at the end of each period.
Finance reconciles the levant storage shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Operations team.
