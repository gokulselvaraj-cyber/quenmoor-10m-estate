# Amer1Inland Condition

Every change to a amer1inland condition is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1inland condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Operations team.
