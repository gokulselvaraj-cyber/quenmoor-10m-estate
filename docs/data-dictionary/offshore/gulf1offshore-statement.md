# Gulf1Offshore Statement

Every change to a gulf1offshore statement is written to the audit table with the user id and a timestamp.
Every change to a gulf1offshore statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
