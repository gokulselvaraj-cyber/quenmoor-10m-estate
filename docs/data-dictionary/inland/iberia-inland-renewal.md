# Iberia Inland Renewal

The nightly batch picks up open iberia inland renewal records and carries them into the bordereau extract.
Finance reconciles the iberia inland renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 10 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
