# Offshore Deductible

The nightly batch picks up open offshore deductible records and carries them into the bordereau extract.
Every change to a offshore deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |

Owner: Reinsurance team.
