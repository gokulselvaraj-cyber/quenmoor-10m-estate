# Apac1Hull Retrocession

The nightly batch picks up open apac1hull retrocession records and carries them into the bordereau extract.
Every change to a apac1hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Finance team.
