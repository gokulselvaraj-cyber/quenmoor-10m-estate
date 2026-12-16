# Levant Cargo Settlement

Every change to a levant cargo settlement is written to the audit table with the user id and a timestamp.
Every change to a levant cargo settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
