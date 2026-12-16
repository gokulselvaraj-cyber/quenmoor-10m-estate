# Nordic1Offshore Retrocession

Every change to a nordic1offshore retrocession is written to the audit table with the user id and a timestamp.
The nordic1offshore retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 10 |
| priority | int | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
