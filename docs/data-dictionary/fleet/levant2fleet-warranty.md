# Levant2Fleet Warranty

Every change to a levant2fleet warranty is written to the audit table with the user id and a timestamp.
The levant2fleet warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| container count | int | 5 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Underwriting team.
