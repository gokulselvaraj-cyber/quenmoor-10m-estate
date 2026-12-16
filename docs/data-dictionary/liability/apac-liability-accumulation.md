# Apac Liability Accumulation

Every change to a apac liability accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
