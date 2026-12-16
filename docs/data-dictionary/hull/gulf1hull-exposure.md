# Gulf1Hull Exposure

Underwriting authority limits apply to the gulf1hull exposure; amounts above the limit go to a referral queue.
Every change to a gulf1hull exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
