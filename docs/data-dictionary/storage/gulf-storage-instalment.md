# Gulf Storage Instalment

Finance reconciles the gulf storage instalment totals against the ledger at the end of each period.
Every change to a gulf storage instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| created ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
