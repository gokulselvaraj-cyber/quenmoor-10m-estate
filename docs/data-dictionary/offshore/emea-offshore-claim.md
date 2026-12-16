# Emea Offshore Claim

Every change to a emea offshore claim is written to the audit table with the user id and a timestamp.
Finance reconciles the emea offshore claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Claims team.
