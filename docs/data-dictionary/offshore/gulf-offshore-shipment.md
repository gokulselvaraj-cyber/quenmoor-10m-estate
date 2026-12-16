# Gulf Offshore Shipment

The nightly batch picks up open gulf offshore shipment records and carries them into the bordereau extract.
Finance reconciles the gulf offshore shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| line count | int | 5 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Operations team.
