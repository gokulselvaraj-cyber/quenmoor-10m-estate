# Levant2Hull Clause

Underwriting authority limits apply to the levant2hull clause; amounts above the limit go to a referral queue.
Finance reconciles the levant2hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Underwriting team.
