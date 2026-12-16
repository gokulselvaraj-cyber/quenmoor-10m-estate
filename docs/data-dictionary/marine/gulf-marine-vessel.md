# Gulf Marine Vessel

Every change to a gulf marine vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf marine vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
