# Emea Liability Manifest

Finance reconciles the emea liability manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea liability manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| effective date | date | 8 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Operations team.
