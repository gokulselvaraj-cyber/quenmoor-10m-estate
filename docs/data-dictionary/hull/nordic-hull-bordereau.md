# Nordic Hull Bordereau

The nightly batch picks up open nordic hull bordereau records and carries them into the bordereau extract.
Finance reconciles the nordic hull bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 10 |
| quantity | int | 9 |
| country code | code | 2 |
| port of loading | str | 5 |
| line count | int | 5 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| treaty ref | str | 12 |

Owner: Finance team.
