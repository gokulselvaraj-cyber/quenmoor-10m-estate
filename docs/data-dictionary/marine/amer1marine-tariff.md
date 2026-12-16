# Amer1Marine Tariff

Finance reconciles the amer1marine tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1marine tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| effective date | date | 8 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Claims team.
