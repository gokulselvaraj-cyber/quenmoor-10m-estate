# Amer Cargo Depot

The amer cargo depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer cargo depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| status code | code | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
