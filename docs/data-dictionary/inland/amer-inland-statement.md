# Amer Inland Statement

Every change to a amer inland statement is written to the audit table with the user id and a timestamp.
Finance reconciles the amer inland statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Underwriting team.
