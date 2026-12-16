# Gulf1Marine Tariff

Finance reconciles the gulf1marine tariff totals against the ledger at the end of each period.
Every change to a gulf1marine tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| quantity | int | 9 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |

Owner: Claims team.
