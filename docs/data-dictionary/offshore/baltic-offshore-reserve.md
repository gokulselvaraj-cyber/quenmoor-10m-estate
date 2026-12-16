# Baltic Offshore Reserve

Finance reconciles the baltic offshore reserve totals against the ledger at the end of each period.
The baltic offshore reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
