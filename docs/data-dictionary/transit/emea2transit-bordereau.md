# Emea2Transit Bordereau

Finance reconciles the emea2transit bordereau totals against the ledger at the end of each period.
The emea2transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
