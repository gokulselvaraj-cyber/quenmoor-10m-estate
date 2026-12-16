# Gulf1Storage Salvage

Every change to a gulf1storage salvage is written to the audit table with the user id and a timestamp.
Every change to a gulf1storage salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
