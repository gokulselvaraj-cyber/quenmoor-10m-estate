# Amer1Offshore Vessel

Every change to a amer1offshore vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1offshore vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created by | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
