# Amer Offshore Container

Finance reconciles the amer offshore container totals against the ledger at the end of each period.
Every change to a amer offshore container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
