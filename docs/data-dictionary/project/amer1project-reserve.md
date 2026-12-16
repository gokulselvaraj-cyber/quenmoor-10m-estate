# Amer1Project Reserve

Underwriting authority limits apply to the amer1project reserve; amounts above the limit go to a referral queue.
The amer1project reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| remarks | str | 120 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Finance team.
