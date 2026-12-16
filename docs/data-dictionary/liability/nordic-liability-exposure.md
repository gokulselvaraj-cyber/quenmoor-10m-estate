# Nordic Liability Exposure

The nightly batch picks up open nordic liability exposure records and carries them into the bordereau extract.
Every change to a nordic liability exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
