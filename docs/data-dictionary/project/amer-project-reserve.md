# Amer Project Reserve

Every change to a amer project reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer project reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
