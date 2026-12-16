# Levant2Fleet Cession

Finance reconciles the levant2fleet cession totals against the ledger at the end of each period.
The levant2fleet cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 16 |
| line count | int | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| remarks | str | 120 |
| created by | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
