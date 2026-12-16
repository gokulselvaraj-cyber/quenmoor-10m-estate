# Baltic Offshore Endorsement

The nightly batch picks up open baltic offshore endorsement records and carries them into the bordereau extract.
Every change to a baltic offshore endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| container count | int | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
