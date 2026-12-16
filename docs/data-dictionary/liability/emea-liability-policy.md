# Emea Liability Policy

The emea liability policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea liability policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
