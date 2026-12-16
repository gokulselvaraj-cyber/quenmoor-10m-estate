# Iberia1Marine Audit

Underwriting authority limits apply to the iberia1marine audit; amounts above the limit go to a referral queue.
The iberia1marine audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Underwriting team.
