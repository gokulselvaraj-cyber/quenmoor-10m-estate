# Gulf1Storage Quote

Every change to a gulf1storage quote is written to the audit table with the user id and a timestamp.
Every change to a gulf1storage quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
