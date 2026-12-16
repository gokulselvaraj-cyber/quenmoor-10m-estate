# Amer Liability Peril

Underwriting authority limits apply to the amer liability peril; amounts above the limit go to a referral queue.
Finance reconciles the amer liability peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
