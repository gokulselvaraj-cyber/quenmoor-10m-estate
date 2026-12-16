# Baltic Fleet Document

Every change to a baltic fleet document is written to the audit table with the user id and a timestamp.
Every change to a baltic fleet document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
