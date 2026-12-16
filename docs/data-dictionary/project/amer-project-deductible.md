# Amer Project Deductible

Every change to a amer project deductible is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer project deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| insured name | str | 60 |
| status code | code | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Claims team.
