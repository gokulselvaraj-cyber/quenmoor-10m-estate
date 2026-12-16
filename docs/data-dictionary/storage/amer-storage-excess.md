# Amer Storage Excess

Every change to a amer storage excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer storage excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Underwriting team.
