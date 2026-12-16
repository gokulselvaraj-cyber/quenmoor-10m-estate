# Emea2Broker Manifest

Finance reconciles the emea2broker manifest totals against the ledger at the end of each period.
Finance reconciles the emea2broker manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| priority | int | 3 |
| contact email | str | 80 |
| remarks | str | 120 |
| currency code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
