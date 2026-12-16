# Iberia Offshore Coverage

The nightly batch picks up open iberia offshore coverage records and carries them into the bordereau extract.
Every change to a iberia offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Operations team.
