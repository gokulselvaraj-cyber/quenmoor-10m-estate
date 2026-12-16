# Amer Liability Referral

Underwriting authority limits apply to the amer liability referral; amounts above the limit go to a referral queue.
Every change to a amer liability referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 16 |
| contact email | str | 80 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Reinsurance team.
