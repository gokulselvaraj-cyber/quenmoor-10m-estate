# Gulf Fleet Incident

Every change to a gulf fleet incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf fleet incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
