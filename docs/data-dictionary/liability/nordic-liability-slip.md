# Nordic Liability Slip

The nightly batch picks up open nordic liability slip records and carries them into the bordereau extract.
Every change to a nordic liability slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Operations team.
