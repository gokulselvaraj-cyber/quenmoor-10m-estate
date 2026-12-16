# Gulf Project Cancellation

The nightly batch picks up open gulf project cancellation records and carries them into the bordereau extract.
Finance reconciles the gulf project cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 10 |
| gross amount | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Operations team.
