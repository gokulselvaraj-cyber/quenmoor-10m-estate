# Gulf Offshore Reserve

Every change to a gulf offshore reserve is written to the audit table with the user id and a timestamp.
Every change to a gulf offshore reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Underwriting team.
