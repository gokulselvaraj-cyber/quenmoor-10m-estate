# Amer Broker Coverage

Finance reconciles the amer broker coverage totals against the ledger at the end of each period.
Every change to a amer broker coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| created by | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Operations team.
