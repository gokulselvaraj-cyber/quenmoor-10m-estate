# Emea1Transit Ledger

Finance reconciles the emea1transit ledger totals against the ledger at the end of each period.
The emea1transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| country code | code | 2 |
| status code | code | 3 |
| broker ref | str | 14 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Claims team.
