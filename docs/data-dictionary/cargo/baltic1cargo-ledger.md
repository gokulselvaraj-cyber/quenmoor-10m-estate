# Baltic1Cargo Ledger

The nightly batch picks up open baltic1cargo ledger records and carries them into the bordereau extract.
Every change to a baltic1cargo ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| container count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Reinsurance team.
