# Iberia Reinsurance Certificate

Finance reconciles the iberia reinsurance certificate totals against the ledger at the end of each period.
Every change to a iberia reinsurance certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| priority | int | 3 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Operations team.
