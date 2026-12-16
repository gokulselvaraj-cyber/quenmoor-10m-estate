# Emea Transit Recovery

Every change to a emea transit recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea transit recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 16 |
| port of loading | str | 5 |
| line count | int | 5 |
| port of discharge | str | 5 |
| priority | int | 3 |
| country code | code | 2 |
| gross amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
