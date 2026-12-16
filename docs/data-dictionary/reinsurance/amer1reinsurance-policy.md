# Amer1Reinsurance Policy

Every change to a amer1reinsurance policy is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1reinsurance policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| contact email | str | 80 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Operations team.
