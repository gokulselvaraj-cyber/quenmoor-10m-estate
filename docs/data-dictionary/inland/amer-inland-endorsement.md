# Amer Inland Endorsement

Every change to a amer inland endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer inland endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
