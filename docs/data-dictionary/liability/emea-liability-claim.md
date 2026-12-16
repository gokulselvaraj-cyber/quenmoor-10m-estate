# Emea Liability Claim

Finance reconciles the emea liability claim totals against the ledger at the end of each period.
Every change to a emea liability claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
