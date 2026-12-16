# Apac Project Shipment

Finance reconciles the apac project shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac project shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
