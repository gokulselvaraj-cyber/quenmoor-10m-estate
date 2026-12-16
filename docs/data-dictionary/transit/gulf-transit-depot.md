# Gulf Transit Depot

Every change to a gulf transit depot is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf transit depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| priority | int | 3 |
| vessel name | str | 40 |
| quantity | int | 9 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Claims team.
