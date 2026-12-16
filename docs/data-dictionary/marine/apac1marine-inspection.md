# Apac1Marine Inspection

Finance reconciles the apac1marine inspection totals against the ledger at the end of each period.
The nightly batch picks up open apac1marine inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Reinsurance team.
