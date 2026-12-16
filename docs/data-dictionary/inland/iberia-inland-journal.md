# Iberia Inland Journal

The nightly batch picks up open iberia inland journal records and carries them into the bordereau extract.
Every change to a iberia inland journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| status code | code | 3 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
