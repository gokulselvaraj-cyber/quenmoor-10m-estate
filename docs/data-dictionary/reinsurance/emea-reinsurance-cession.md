# Emea Reinsurance Cession

Every change to a emea reinsurance cession is written to the audit table with the user id and a timestamp.
Finance reconciles the emea reinsurance cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Claims team.
