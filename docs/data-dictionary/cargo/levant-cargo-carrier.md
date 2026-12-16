# Levant Cargo Carrier

The nightly batch picks up open levant cargo carrier records and carries them into the bordereau extract.
Finance reconciles the levant cargo carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Operations team.
