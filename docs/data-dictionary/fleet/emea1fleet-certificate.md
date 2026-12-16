# Emea1Fleet Certificate

Finance reconciles the emea1fleet certificate totals against the ledger at the end of each period.
The emea1fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
