# Levant Marine Exposure

Every change to a levant marine exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the levant marine exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| peril code | code | 4 |
| status code | code | 3 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| country code | code | 2 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Operations team.
