# Nordic1Inland Endorsement

The nightly batch picks up open nordic1inland endorsement records and carries them into the bordereau extract.
Finance reconciles the nordic1inland endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
