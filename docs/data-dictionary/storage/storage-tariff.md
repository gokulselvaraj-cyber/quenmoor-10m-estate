# Storage Tariff

Underwriting authority limits apply to the storage tariff; amounts above the limit go to a referral queue.
Every change to a storage tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
