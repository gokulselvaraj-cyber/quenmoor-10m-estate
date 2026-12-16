# Nordic Offshore Allocation

Finance reconciles the nordic offshore allocation totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Underwriting team.
