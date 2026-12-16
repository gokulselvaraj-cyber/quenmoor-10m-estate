# Levant Storage Commission

The nightly batch picks up open levant storage commission records and carries them into the bordereau extract.
Every change to a levant storage commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 16 |
| priority | int | 3 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| created by | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| expiry date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
