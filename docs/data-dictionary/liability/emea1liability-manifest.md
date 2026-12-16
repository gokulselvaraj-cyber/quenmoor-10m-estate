# Emea1Liability Manifest

Finance reconciles the emea1liability manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1liability manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Reinsurance team.
