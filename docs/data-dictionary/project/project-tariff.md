# Project Tariff

Underwriting authority limits apply to the project tariff; amounts above the limit go to a referral queue.
Finance reconciles the project tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| quantity | int | 9 |
| created by | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Underwriting team.
