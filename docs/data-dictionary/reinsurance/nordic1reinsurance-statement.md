# Nordic1Reinsurance Statement

The nordic1reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1reinsurance statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| container count | int | 5 |
| line count | int | 5 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
