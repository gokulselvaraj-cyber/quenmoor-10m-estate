# Iberia Project Hold

Every change to a iberia project hold is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia project hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
