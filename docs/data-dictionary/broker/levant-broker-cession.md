# Levant Broker Cession

Underwriting authority limits apply to the levant broker cession; amounts above the limit go to a referral queue.
Every change to a levant broker cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
