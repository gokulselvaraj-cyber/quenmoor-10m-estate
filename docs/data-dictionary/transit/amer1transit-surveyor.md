# Amer1Transit Surveyor

Finance reconciles the amer1transit surveyor totals against the ledger at the end of each period.
Every change to a amer1transit surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Finance team.
