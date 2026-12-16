# Apac1Reinsurance Inspection

The nightly batch picks up open apac1reinsurance inspection records and carries them into the bordereau extract.
Finance reconciles the apac1reinsurance inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 10 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Operations team.
