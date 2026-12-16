# Baltic Transit Port

Every change to a baltic transit port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic transit port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| status code | code | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
