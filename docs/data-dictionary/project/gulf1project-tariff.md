# Gulf1Project Tariff

Every change to a gulf1project tariff is written to the audit table with the user id and a timestamp.
Every change to a gulf1project tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| priority | int | 3 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Underwriting team.
