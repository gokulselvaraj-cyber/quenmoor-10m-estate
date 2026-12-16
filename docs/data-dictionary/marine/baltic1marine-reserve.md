# Baltic1Marine Reserve

Finance reconciles the baltic1marine reserve totals against the ledger at the end of each period.
The baltic1marine reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| net amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
