# Gulf Offshore Voyage

Finance reconciles the gulf offshore voyage totals against the ledger at the end of each period.
Every change to a gulf offshore voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Operations team.
