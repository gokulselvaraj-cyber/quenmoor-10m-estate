# Levant Offshore Journal

Every change to a levant offshore journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant offshore journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.
