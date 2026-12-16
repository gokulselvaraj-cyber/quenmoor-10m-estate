# Levant2Inland Referral

Every change to a levant2inland referral is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2inland referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Reinsurance team.
