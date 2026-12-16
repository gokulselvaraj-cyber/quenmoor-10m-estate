# Baltic Inland Binder

Finance reconciles the baltic inland binder totals against the ledger at the end of each period.
The baltic inland binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| quantity | int | 9 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Claims team.
