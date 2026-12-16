# Apac Transit Audit

Finance reconciles the apac transit audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac transit audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| status code | code | 3 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
