# Baltic1Transit Commission

Every change to a baltic1transit commission is written to the audit table with the user id and a timestamp.
The baltic1transit commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.
