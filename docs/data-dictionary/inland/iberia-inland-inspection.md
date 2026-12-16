# Iberia Inland Inspection

Every change to a iberia inland inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia inland inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 10 |
| insured name | str | 60 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| sum insured | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Operations team.
