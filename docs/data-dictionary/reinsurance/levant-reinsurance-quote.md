# Levant Reinsurance Quote

Underwriting authority limits apply to the levant reinsurance quote; amounts above the limit go to a referral queue.
Every change to a levant reinsurance quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
