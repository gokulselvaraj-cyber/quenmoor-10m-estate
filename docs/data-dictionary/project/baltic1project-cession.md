# Baltic1Project Cession

Every change to a baltic1project cession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1project cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| status code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Underwriting team.
