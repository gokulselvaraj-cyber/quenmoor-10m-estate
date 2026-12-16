# Amer Liability Insured

The amer liability insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer liability insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
