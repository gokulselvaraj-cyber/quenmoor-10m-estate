# Apac1Transit Document

The nightly batch picks up open apac1transit document records and carries them into the bordereau extract.
Every change to a apac1transit document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |

Owner: Reinsurance team.
