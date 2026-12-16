# Apac Reinsurance Voyage

Finance reconciles the apac reinsurance voyage totals against the ledger at the end of each period.
Every change to a apac reinsurance voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 16 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| priority | int | 3 |
| container count | int | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Operations team.
