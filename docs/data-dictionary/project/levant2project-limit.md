# Levant2Project Limit

Underwriting authority limits apply to the levant2project limit; amounts above the limit go to a referral queue.
Every change to a levant2project limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
