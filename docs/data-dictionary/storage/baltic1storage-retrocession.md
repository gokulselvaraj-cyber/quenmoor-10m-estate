# Baltic1Storage Retrocession

The nightly batch picks up open baltic1storage retrocession records and carries them into the bordereau extract.
Every change to a baltic1storage retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Finance team.
