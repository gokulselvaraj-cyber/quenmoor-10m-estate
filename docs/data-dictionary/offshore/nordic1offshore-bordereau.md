# Nordic1Offshore Bordereau

The nordic1offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1offshore bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Claims team.
