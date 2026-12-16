# Amer1Offshore Manifest

Every change to a amer1offshore manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1offshore manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
