# Storage Policy

Every change to a storage policy is written to the audit table with the user id and a timestamp.
The storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| status code | code | 3 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Claims team.
