# Gulf Marine Cession

The gulf marine cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| priority | int | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Claims team.
