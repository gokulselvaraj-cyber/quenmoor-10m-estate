# Offshore Manifest

Finance reconciles the offshore manifest totals against the ledger at the end of each period.
Every change to a offshore manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
