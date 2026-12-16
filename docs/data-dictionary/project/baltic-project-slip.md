# Baltic Project Slip

Every change to a baltic project slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic project slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| quantity | int | 9 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| created by | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
