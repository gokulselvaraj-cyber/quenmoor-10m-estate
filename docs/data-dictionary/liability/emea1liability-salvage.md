# Emea1Liability Salvage

The emea1liability salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1liability salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| line count | int | 5 |
| quantity | int | 9 |
| settlement date | date | 8 |
| created by | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
