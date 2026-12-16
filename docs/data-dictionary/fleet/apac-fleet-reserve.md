# Apac Fleet Reserve

Every change to a apac fleet reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac fleet reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 10 |
| priority | int | 3 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| status code | code | 3 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
