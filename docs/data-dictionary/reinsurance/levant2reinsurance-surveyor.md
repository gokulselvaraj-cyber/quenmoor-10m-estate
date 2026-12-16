# Levant2Reinsurance Surveyor

Every change to a levant2reinsurance surveyor is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2reinsurance surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| priority | int | 3 |
| currency code | code | 3 |
| created by | str | 12 |

Owner: Operations team.
