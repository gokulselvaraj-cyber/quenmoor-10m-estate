# Emea Marine Ledger

Every change to a emea marine ledger is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea marine ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Finance team.
