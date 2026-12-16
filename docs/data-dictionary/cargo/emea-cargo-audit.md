# Emea Cargo Audit

The emea cargo audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea cargo audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Underwriting team.
