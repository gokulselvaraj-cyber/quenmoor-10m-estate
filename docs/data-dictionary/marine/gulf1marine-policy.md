# Gulf1Marine Policy

Every change to a gulf1marine policy is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1marine policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |

Owner: Reinsurance team.
