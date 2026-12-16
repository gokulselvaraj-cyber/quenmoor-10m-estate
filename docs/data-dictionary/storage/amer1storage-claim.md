# Amer1Storage Claim

Every change to a amer1storage claim is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1storage claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Operations team.
