# Levant Broker Cancellation

Finance reconciles the levant broker cancellation totals against the ledger at the end of each period.
Every change to a levant broker cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| effective date | date | 8 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Underwriting team.
