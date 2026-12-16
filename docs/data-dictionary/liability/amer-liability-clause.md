# Amer Liability Clause

Finance reconciles the amer liability clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer liability clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Reinsurance team.
