# Emea2Broker Referral

Every change to a emea2broker referral is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2broker referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |

Owner: Underwriting team.
