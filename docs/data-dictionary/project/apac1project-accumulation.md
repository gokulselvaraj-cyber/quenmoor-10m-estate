# Apac1Project Accumulation

Every change to a apac1project accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1project accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| treaty ref | str | 12 |

Owner: Finance team.
