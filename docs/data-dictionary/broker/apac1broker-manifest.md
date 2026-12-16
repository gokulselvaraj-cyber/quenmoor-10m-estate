# Apac1Broker Manifest

Finance reconciles the apac1broker manifest totals against the ledger at the end of each period.
Every change to a apac1broker manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| priority | int | 3 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
