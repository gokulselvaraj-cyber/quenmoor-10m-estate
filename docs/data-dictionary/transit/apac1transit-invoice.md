# Apac1Transit Invoice

The nightly batch picks up open apac1transit invoice records and carries them into the bordereau extract.
Every change to a apac1transit invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
