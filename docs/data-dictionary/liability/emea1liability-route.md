# Emea1Liability Route

Finance reconciles the emea1liability route totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Operations team.
