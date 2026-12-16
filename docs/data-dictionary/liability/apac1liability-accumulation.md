# Apac1Liability Accumulation

Every change to a apac1liability accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Underwriting team.
