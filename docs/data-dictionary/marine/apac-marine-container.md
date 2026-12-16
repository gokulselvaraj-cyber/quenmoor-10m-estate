# Apac Marine Container

Every change to a apac marine container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac marine container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Claims team.
