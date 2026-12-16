# Emea2Project Payment

The emea2project payment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2project payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| cargo class | code | 4 |
| status code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
