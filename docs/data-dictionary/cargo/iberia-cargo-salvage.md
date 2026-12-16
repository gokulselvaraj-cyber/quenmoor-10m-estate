# Iberia Cargo Salvage

Every change to a iberia cargo salvage is written to the audit table with the user id and a timestamp.
Every change to a iberia cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| created by | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Underwriting team.
