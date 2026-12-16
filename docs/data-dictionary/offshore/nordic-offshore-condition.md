# Nordic Offshore Condition

Underwriting authority limits apply to the nordic offshore condition; amounts above the limit go to a referral queue.
Every change to a nordic offshore condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| country code | code | 2 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Reinsurance team.
