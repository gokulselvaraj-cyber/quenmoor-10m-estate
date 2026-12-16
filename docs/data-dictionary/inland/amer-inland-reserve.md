# Amer Inland Reserve

Every change to a amer inland reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer inland reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| priority | int | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
