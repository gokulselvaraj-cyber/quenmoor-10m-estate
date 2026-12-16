# Amer1Project Manifest

Every change to a amer1project manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1project manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
