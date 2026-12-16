# Nordic Fleet Instalment

Every change to a nordic fleet instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic fleet instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| created by | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| container count | int | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Operations team.
