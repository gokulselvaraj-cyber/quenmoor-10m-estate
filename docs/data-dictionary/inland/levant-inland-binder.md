# Levant Inland Binder

Underwriting authority limits apply to the levant inland binder; amounts above the limit go to a referral queue.
Finance reconciles the levant inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
