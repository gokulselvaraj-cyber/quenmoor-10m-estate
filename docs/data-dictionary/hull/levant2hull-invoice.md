# Levant2Hull Invoice

Underwriting authority limits apply to the levant2hull invoice; amounts above the limit go to a referral queue.
Finance reconciles the levant2hull invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
