# Nordic1Liability Lineslip

Every change to a nordic1liability lineslip is written to the audit table with the user id and a timestamp.
The nordic1liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
