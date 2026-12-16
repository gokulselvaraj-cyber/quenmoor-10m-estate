# Emea Transit Invoice

Finance reconciles the emea transit invoice totals against the ledger at the end of each period.
The emea transit invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Operations team.
