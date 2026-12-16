# Emea2Inland Insured

The emea2inland insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2inland insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
