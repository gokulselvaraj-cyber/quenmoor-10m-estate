# Iberia Hull Deductible

The nightly batch picks up open iberia hull deductible records and carries them into the bordereau extract.
Every change to a iberia hull deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| vessel name | str | 40 |
| port of loading | str | 5 |

Owner: Claims team.
