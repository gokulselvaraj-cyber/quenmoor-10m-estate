# Levant2Project Quote

Every change to a levant2project quote is written to the audit table with the user id and a timestamp.
The levant2project quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Underwriting team.
