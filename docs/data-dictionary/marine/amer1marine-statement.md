# Amer1Marine Statement

The nightly batch picks up open amer1marine statement records and carries them into the bordereau extract.
Every change to a amer1marine statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Finance team.
