# Nordic Cargo Retrocession

The nightly batch picks up open nordic cargo retrocession records and carries them into the bordereau extract.
Finance reconciles the nordic cargo retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Underwriting team.
