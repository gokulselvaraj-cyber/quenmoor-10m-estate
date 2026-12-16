# Levant Hull Tariff

Underwriting authority limits apply to the levant hull tariff; amounts above the limit go to a referral queue.
Finance reconciles the levant hull tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| created ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Operations team.
