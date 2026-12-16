# Baltic1Reinsurance Exposure

The nightly batch picks up open baltic1reinsurance exposure records and carries them into the bordereau extract.
Every change to a baltic1reinsurance exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Operations team.
