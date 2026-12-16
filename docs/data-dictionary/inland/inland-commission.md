# Inland Commission

Underwriting authority limits apply to the inland commission; amounts above the limit go to a referral queue.
The inland commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| tax amount | dec | 13 |

Owner: Claims team.
