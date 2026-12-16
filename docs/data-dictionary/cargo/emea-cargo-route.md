# Emea Cargo Route

The emea cargo route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea cargo route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Operations team.
