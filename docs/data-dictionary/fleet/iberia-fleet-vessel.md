# Iberia Fleet Vessel

Every change to a iberia fleet vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia fleet vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Claims team.
