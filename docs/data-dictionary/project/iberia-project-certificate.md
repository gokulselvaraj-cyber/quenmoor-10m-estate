# Iberia Project Certificate

Finance reconciles the iberia project certificate totals against the ledger at the end of each period.
The iberia project certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| voyage ref | str | 16 |
| contact email | str | 80 |

Owner: Underwriting team.
