# Amer Reinsurance Exclusion

Underwriting authority limits apply to the amer reinsurance exclusion; amounts above the limit go to a referral queue.
Finance reconciles the amer reinsurance exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Underwriting team.
