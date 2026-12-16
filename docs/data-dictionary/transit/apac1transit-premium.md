# Apac1Transit Premium

The nightly batch picks up open apac1transit premium records and carries them into the bordereau extract.
Every change to a apac1transit premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 10 |
| priority | int | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
