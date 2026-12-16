# Amer1Cargo Statement

Every change to a amer1cargo statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created by | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Underwriting team.
