# Iberia1Offshore Depot

Underwriting authority limits apply to the iberia1offshore depot; amounts above the limit go to a referral queue.
The iberia1offshore depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| line count | int | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
