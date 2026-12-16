# Iberia Hull Tariff

Underwriting authority limits apply to the iberia hull tariff; amounts above the limit go to a referral queue.
Finance reconciles the iberia hull tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| priority | int | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| country code | code | 2 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
