# Apac Fleet Deductible

The nightly batch picks up open apac fleet deductible records and carries them into the bordereau extract.
The nightly batch picks up open apac fleet deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
