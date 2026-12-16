# Emea Cargo Payment

Finance reconciles the emea cargo payment totals against the ledger at the end of each period.
Finance reconciles the emea cargo payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| currency code | code | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Operations team.
