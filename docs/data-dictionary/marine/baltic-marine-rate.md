# Baltic Marine Rate

The nightly batch picks up open baltic marine rate records and carries them into the bordereau extract.
Every change to a baltic marine rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Claims team.
