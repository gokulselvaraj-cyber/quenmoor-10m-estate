# Apac1Fleet Claim

The nightly batch picks up open apac1fleet claim records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1fleet claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 10 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Claims team.
