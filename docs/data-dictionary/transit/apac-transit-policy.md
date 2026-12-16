# Apac Transit Policy

The nightly batch picks up open apac transit policy records and carries them into the bordereau extract.
Every change to a apac transit policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Underwriting team.
