# Iberia Project Incident

The iberia project incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia project incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| priority | int | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Underwriting team.
