# Apac1Reinsurance Surveyor

Every change to a apac1reinsurance surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1reinsurance surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Finance team.
