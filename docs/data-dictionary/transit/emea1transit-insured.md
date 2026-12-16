# Emea1Transit Insured

Finance reconciles the emea1transit insured totals against the ledger at the end of each period.
Every change to a emea1transit insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| remarks | str | 120 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
