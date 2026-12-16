# Baltic Cargo Ledger

The nightly batch picks up open baltic cargo ledger records and carries them into the bordereau extract.
Every change to a baltic cargo ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| net amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Finance team.
