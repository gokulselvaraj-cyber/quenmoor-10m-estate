# Iberia1Marine Tariff

Underwriting authority limits apply to the iberia1marine tariff; amounts above the limit go to a referral queue.
Finance reconciles the iberia1marine tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |

Owner: Claims team.
