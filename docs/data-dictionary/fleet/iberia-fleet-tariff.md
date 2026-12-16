# Iberia Fleet Tariff

Finance reconciles the iberia fleet tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia fleet tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| country code | code | 2 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Reinsurance team.
