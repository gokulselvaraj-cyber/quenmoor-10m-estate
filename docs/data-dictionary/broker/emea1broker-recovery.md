# Emea1Broker Recovery

Every change to a emea1broker recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Claims team.
