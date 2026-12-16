# Gulf Broker Quote

Every change to a gulf broker quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf broker quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
