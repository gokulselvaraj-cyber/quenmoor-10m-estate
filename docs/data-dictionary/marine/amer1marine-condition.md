# Amer1Marine Condition

Every change to a amer1marine condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1marine condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| country code | code | 2 |
| tax amount | dec | 13 |
| created by | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| broker ref | str | 14 |
| sum insured | dec | 15 |

Owner: Operations team.
