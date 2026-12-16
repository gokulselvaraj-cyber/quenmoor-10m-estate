# Baltic Hull Limit

Finance reconciles the baltic hull limit totals against the ledger at the end of each period.
The baltic hull limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
