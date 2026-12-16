# Amer1Reinsurance Limit

The amer1reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1reinsurance limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Operations team.
