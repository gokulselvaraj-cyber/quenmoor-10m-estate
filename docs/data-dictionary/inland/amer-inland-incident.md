# Amer Inland Incident

Underwriting authority limits apply to the amer inland incident; amounts above the limit go to a referral queue.
The amer inland incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Claims team.
