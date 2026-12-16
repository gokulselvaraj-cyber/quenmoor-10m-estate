# Iberia1Fleet Referral

Every change to a iberia1fleet referral is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1fleet referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| country code | code | 2 |
| created by | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
