# Gulf Storage Policy

Every change to a gulf storage policy is written to the audit table with the user id and a timestamp.
The gulf storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
