# Iberia1Cargo Warranty

Every change to a iberia1cargo warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1cargo warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Underwriting team.
