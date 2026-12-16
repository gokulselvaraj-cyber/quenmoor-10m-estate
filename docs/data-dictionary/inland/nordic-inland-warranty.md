# Nordic Inland Warranty

The nightly batch picks up open nordic inland warranty records and carries them into the bordereau extract.
Every change to a nordic inland warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.
