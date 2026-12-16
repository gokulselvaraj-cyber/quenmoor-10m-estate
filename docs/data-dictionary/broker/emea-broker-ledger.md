# Emea Broker Ledger

The emea broker ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea broker ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Underwriting team.
