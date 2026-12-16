# Amer Offshore Retrocession

The amer offshore retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer offshore retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Claims team.
