# Amer Offshore Deductible

The amer offshore deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer offshore deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| country code | code | 2 |
| port of loading | str | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
