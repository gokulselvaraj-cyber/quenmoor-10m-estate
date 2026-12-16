# Gulf1Offshore Condition

Every change to a gulf1offshore condition is written to the audit table with the user id and a timestamp.
The gulf1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 10 |
| line count | int | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Reinsurance team.
