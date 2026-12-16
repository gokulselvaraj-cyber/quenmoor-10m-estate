# Iberia1Marine Limit

The nightly batch picks up open iberia1marine limit records and carries them into the bordereau extract.
Finance reconciles the iberia1marine limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Underwriting team.
