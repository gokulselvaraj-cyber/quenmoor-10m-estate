# Gulf Project Manifest

Every change to a gulf project manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf project manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 16 |
| quantity | int | 9 |
| created by | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
