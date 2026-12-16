# Emea Cargo Container

The emea cargo container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea cargo container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Reinsurance team.
