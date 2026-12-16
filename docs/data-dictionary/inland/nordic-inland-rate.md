# Nordic Inland Rate

Every change to a nordic inland rate is written to the audit table with the user id and a timestamp.
The nordic inland rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
