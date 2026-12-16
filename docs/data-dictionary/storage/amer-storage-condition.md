# Amer Storage Condition

Every change to a amer storage condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer storage condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| priority | int | 3 |
| created by | str | 12 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
