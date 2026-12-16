# Marine Rate

The marine rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a marine rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
