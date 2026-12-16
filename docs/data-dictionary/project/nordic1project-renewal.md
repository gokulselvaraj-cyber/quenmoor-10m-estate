# Nordic1Project Renewal

The nightly batch picks up open nordic1project renewal records and carries them into the bordereau extract.
Finance reconciles the nordic1project renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Reinsurance team.
