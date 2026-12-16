# Iberia Cargo Carrier

Finance reconciles the iberia cargo carrier totals against the ledger at the end of each period.
Every change to a iberia cargo carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Underwriting team.
