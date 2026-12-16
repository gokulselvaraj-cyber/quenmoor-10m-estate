# Emea2Broker Ledger

Underwriting authority limits apply to the emea2broker ledger; amounts above the limit go to a referral queue.
The emea2broker ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Finance team.
