# Emea2Liability Referral

Underwriting authority limits apply to the emea2liability referral; amounts above the limit go to a referral queue.
Finance reconciles the emea2liability referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| remarks | str | 120 |
| vessel name | str | 40 |
| country code | code | 2 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
