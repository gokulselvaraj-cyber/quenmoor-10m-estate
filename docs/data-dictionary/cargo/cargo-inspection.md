# Cargo Inspection

The nightly batch picks up open cargo inspection records and carries them into the bordereau extract.
Finance reconciles the cargo inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |

Owner: Operations team.
