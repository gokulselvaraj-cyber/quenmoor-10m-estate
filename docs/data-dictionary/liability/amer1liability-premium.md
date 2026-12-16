# Amer1Liability Premium

Finance reconciles the amer1liability premium totals against the ledger at the end of each period.
The amer1liability premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
