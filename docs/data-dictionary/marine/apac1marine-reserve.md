# Apac1Marine Reserve

Underwriting authority limits apply to the apac1marine reserve; amounts above the limit go to a referral queue.
The apac1marine reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
