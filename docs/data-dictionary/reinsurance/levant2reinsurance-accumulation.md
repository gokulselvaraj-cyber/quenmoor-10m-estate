# Levant2Reinsurance Accumulation

Every change to a levant2reinsurance accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2reinsurance accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Operations team.
