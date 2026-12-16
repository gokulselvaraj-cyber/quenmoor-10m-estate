# Levant2Project Exclusion

Every change to a levant2project exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Operations team.
