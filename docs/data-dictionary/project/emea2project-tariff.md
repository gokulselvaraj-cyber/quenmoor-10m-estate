# Emea2Project Tariff

Underwriting authority limits apply to the emea2project tariff; amounts above the limit go to a referral queue.
Finance reconciles the emea2project tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
