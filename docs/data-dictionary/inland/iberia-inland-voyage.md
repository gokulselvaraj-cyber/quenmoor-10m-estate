# Iberia Inland Voyage

Underwriting authority limits apply to the iberia inland voyage; amounts above the limit go to a referral queue.
The iberia inland voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Underwriting team.
