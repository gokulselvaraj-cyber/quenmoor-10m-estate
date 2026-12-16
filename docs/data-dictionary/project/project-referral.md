# Project Referral

The nightly batch picks up open project referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the project referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| created by | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Finance team.
