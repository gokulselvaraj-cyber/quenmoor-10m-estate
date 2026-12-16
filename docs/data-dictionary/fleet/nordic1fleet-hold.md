# Nordic1Fleet Hold

Every change to a nordic1fleet hold is written to the audit table with the user id and a timestamp.
Every change to a nordic1fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Claims team.
