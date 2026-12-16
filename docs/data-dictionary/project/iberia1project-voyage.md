# Iberia1Project Voyage

Every change to a iberia1project voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1project voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| currency code | code | 3 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Finance team.
