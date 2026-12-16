# Nordic Cargo Port

The nightly batch picks up open nordic cargo port records and carries them into the bordereau extract.
Finance reconciles the nordic cargo port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |
| status code | code | 3 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Operations team.
