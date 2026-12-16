# Gulf1Liability Insured

The nightly batch picks up open gulf1liability insured records and carries them into the bordereau extract.
Finance reconciles the gulf1liability insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| status code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |

Owner: Operations team.
