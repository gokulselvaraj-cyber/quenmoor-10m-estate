# Liability Retrocession

The liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a liability retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| currency code | code | 3 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| created by | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
