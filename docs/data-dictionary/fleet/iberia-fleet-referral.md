# Iberia Fleet Referral

Every change to a iberia fleet referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia fleet referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
