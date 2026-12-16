# Apac1Storage Shipment

Finance reconciles the apac1storage shipment totals against the ledger at the end of each period.
The nightly batch picks up open apac1storage shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Operations team.
