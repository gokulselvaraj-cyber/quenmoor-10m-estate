# Amer1Cargo Container

Every change to a amer1cargo container is written to the audit table with the user id and a timestamp.
Every change to a amer1cargo container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |

Owner: Reinsurance team.
