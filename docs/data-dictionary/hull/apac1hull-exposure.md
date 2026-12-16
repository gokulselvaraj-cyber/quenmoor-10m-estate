# Apac1Hull Exposure

Underwriting authority limits apply to the apac1hull exposure; amounts above the limit go to a referral queue.
Every change to a apac1hull exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Reinsurance team.
