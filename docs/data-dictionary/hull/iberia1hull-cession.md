# Iberia1Hull Cession

The nightly batch picks up open iberia1hull cession records and carries them into the bordereau extract.
Every change to a iberia1hull cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Finance team.
