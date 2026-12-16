# Amer Inland Salvage

Every change to a amer inland salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer inland salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |

Owner: Underwriting team.
