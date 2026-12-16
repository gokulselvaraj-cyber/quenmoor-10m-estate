# Emea Transit Retrocession

Finance reconciles the emea transit retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea transit retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Finance team.
