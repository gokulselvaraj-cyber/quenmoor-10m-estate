# Fleet Condition

Underwriting authority limits apply to the fleet condition; amounts above the limit go to a referral queue.
Every change to a fleet condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
