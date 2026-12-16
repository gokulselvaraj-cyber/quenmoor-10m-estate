# Apac1Reinsurance Statement

The apac1reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1reinsurance statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Claims team.
