# Broker Treaty

Underwriting authority limits apply to the broker treaty; amounts above the limit go to a referral queue.
The broker treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Operations team.
