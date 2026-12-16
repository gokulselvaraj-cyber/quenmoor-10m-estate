# Gulf Project Accumulation

Every change to a gulf project accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf project accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Operations team.
