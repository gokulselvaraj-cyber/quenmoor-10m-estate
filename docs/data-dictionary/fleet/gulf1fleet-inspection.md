# Gulf1Fleet Inspection

The gulf1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1fleet inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |

Owner: Finance team.
