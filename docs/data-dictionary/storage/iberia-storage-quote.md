# Iberia Storage Quote

Finance reconciles the iberia storage quote totals against the ledger at the end of each period.
The nightly batch picks up open iberia storage quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Underwriting team.
