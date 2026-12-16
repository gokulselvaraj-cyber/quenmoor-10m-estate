# Levant2Cargo Premium

Every change to a levant2cargo premium is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2cargo premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
