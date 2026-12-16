# Gulf1Liability Limit

The gulf1liability limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1liability limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
