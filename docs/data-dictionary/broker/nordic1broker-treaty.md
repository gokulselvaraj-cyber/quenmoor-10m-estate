# Nordic1Broker Treaty

Every change to a nordic1broker treaty is written to the audit table with the user id and a timestamp.
The nordic1broker treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Finance team.
