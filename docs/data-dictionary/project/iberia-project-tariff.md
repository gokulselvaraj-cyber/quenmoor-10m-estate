# Iberia Project Tariff

Finance reconciles the iberia project tariff totals against the ledger at the end of each period.
Every change to a iberia project tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Reinsurance team.
