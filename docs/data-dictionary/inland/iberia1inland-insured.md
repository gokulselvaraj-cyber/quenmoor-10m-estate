# Iberia1Inland Insured

Finance reconciles the iberia1inland insured totals against the ledger at the end of each period.
The nightly batch picks up open iberia1inland insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |
| lien flag | bool | 1 |

Owner: Underwriting team.
