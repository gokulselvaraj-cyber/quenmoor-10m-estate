# Levant Marine Renewal

The nightly batch picks up open levant marine renewal records and carries them into the bordereau extract.
Finance reconciles the levant marine renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| created by | str | 12 |
| insured name | str | 60 |
| expiry date | date | 8 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Underwriting team.
