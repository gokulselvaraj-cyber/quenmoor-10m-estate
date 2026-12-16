# Nordic1Offshore Condition

The nordic1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1offshore condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| expiry date | date | 8 |
| remarks | str | 120 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
