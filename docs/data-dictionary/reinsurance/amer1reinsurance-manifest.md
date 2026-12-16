# Amer1Reinsurance Manifest

Every change to a amer1reinsurance manifest is written to the audit table with the user id and a timestamp.
Every change to a amer1reinsurance manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Operations team.
