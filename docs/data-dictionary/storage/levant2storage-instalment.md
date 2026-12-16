# Levant2Storage Instalment

Underwriting authority limits apply to the levant2storage instalment; amounts above the limit go to a referral queue.
Finance reconciles the levant2storage instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
