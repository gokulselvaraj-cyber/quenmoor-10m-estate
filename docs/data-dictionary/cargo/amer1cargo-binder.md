# Amer1Cargo Binder

Finance reconciles the amer1cargo binder totals against the ledger at the end of each period.
The amer1cargo binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| container count | int | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| port of loading | str | 5 |
| expiry date | date | 8 |

Owner: Claims team.
