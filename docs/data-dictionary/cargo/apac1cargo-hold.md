# Apac1Cargo Hold

The nightly batch picks up open apac1cargo hold records and carries them into the bordereau extract.
Every change to a apac1cargo hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
