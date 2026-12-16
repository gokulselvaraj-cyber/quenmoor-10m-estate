# Broker Ledger

Every change to a broker ledger is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
