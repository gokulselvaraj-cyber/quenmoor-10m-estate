# Baltic Storage Referral

Every change to a baltic storage referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic storage referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Operations team.
