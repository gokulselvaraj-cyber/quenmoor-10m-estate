# Fleet Peril

The nightly batch picks up open fleet peril records and carries them into the bordereau extract.
Every change to a fleet peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Operations team.
