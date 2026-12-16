# Iberia1Inland Depot

The iberia1inland depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1inland depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
