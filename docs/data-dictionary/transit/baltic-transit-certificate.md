# Baltic Transit Certificate

Every change to a baltic transit certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic transit certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Finance team.
