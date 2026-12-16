# Levant2Marine Cession

Finance reconciles the levant2marine cession totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2marine cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| priority | int | 3 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Operations team.
