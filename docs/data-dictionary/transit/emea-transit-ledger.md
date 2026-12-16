# Emea Transit Ledger

Finance reconciles the emea transit ledger totals against the ledger at the end of each period.
Every change to a emea transit ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| priority | int | 3 |
| updated ts | ts | 26 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
