# Emea1Cargo Insured

The nightly batch picks up open emea1cargo insured records and carries them into the bordereau extract.
Every change to a emea1cargo insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| line count | int | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
