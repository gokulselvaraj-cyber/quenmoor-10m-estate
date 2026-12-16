# Baltic1Hull Inspection

The nightly batch picks up open baltic1hull inspection records and carries them into the bordereau extract.
Every change to a baltic1hull inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| container count | int | 5 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Operations team.
