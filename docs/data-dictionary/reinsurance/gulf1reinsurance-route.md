# Gulf1Reinsurance Route

The gulf1reinsurance route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1reinsurance route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Claims team.
