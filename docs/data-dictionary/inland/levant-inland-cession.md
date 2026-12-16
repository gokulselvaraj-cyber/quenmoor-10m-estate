# Levant Inland Cession

Underwriting authority limits apply to the levant inland cession; amounts above the limit go to a referral queue.
Finance reconciles the levant inland cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| line count | int | 5 |

Owner: Reinsurance team.
