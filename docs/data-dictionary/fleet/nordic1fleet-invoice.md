# Nordic1Fleet Invoice

The nordic1fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1fleet invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 16 |
| sum insured | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
