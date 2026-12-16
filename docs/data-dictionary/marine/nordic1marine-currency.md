# Nordic1Marine Currency

Finance reconciles the nordic1marine currency totals against the ledger at the end of each period.
The nightly batch picks up open nordic1marine currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| remarks | str | 120 |
| priority | int | 3 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Reinsurance team.
