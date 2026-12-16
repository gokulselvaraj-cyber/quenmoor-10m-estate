# Iberia Broker Accumulation

Finance reconciles the iberia broker accumulation totals against the ledger at the end of each period.
Every change to a iberia broker accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| sum insured | dec | 15 |

Owner: Claims team.
