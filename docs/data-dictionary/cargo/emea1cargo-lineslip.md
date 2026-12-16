# Emea1Cargo Lineslip

Finance reconciles the emea1cargo lineslip totals against the ledger at the end of each period.
Every change to a emea1cargo lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
