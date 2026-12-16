# Gulf Project Commission

The nightly batch picks up open gulf project commission records and carries them into the bordereau extract.
Every change to a gulf project commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 16 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| effective date | date | 8 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
