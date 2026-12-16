# Amer1Liability Coverage

Underwriting authority limits apply to the amer1liability coverage; amounts above the limit go to a referral queue.
Finance reconciles the amer1liability coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| line count | int | 5 |
| created by | str | 12 |

Owner: Reinsurance team.
