# Apac Liability Commission

The apac liability commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac liability commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
