# Baltic Offshore Manifest

The nightly batch picks up open baltic offshore manifest records and carries them into the bordereau extract.
Every change to a baltic offshore manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Underwriting team.
