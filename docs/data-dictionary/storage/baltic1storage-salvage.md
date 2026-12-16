# Baltic1Storage Salvage

Every change to a baltic1storage salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1storage salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| line count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
