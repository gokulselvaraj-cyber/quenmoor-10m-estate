# Amer1Marine Payment

Every change to a amer1marine payment is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1marine payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| quantity | int | 9 |
| created by | str | 12 |

Owner: Operations team.
