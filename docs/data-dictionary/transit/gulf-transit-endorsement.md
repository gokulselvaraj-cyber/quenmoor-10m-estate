# Gulf Transit Endorsement

Every change to a gulf transit endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf transit endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| line count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| contact email | str | 80 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Operations team.
