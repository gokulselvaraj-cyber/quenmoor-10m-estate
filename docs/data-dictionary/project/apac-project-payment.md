# Apac Project Payment

The nightly batch picks up open apac project payment records and carries them into the bordereau extract.
The nightly batch picks up open apac project payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| container count | int | 5 |
| insured name | str | 60 |
| country code | code | 2 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
