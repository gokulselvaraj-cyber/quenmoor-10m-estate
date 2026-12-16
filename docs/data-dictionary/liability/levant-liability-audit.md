# Levant Liability Audit

Every change to a levant liability audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant liability audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Finance team.
