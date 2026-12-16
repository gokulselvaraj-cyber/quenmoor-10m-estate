# Apac Hull Policy

The nightly batch picks up open apac hull policy records and carries them into the bordereau extract.
Every change to a apac hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| country code | code | 2 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Claims team.
