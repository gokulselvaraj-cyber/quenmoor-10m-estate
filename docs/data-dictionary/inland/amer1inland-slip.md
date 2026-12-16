# Amer1Inland Slip

The amer1inland slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1inland slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Finance team.
