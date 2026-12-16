# Levant2Fleet Certificate

Every change to a levant2fleet certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| broker ref | str | 14 |
| status code | code | 3 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
