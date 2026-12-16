# Levant Marine Treaty

Finance reconciles the levant marine treaty totals against the ledger at the end of each period.
The nightly batch picks up open levant marine treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Underwriting team.
