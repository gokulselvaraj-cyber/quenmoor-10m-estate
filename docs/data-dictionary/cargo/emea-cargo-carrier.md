# Emea Cargo Carrier

Underwriting authority limits apply to the emea cargo carrier; amounts above the limit go to a referral queue.
Every change to a emea cargo carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
