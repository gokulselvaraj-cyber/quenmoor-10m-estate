# Levant Fleet Vessel

Underwriting authority limits apply to the levant fleet vessel; amounts above the limit go to a referral queue.
Every change to a levant fleet vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |

Owner: Claims team.
