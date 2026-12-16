# Emea1Fleet Referral

The nightly batch picks up open emea1fleet referral records and carries them into the bordereau extract.
Every change to a emea1fleet referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
