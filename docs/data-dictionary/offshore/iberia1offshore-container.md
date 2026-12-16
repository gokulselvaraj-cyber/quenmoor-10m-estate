# Iberia1Offshore Container

The iberia1offshore container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1offshore container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| line count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Reinsurance team.
