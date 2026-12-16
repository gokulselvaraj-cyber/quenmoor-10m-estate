# Baltic1Hull Carrier

Finance reconciles the baltic1hull carrier totals against the ledger at the end of each period.
Every change to a baltic1hull carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Claims team.
