# Baltic1Hull Exposure

The nightly batch picks up open baltic1hull exposure records and carries them into the bordereau extract.
Every change to a baltic1hull exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| contact email | str | 80 |
| status code | code | 3 |
| priority | int | 3 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
