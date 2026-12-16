# Iberia Hull Retrocession

The iberia hull retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| peril code | code | 4 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Reinsurance team.
