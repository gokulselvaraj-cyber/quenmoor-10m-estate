# Baltic1Liability Accumulation

The nightly batch picks up open baltic1liability accumulation records and carries them into the bordereau extract.
Every change to a baltic1liability accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |
| broker ref | str | 14 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Claims team.
