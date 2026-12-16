# Emea2Broker Recovery

Every change to a emea2broker recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Underwriting team.
