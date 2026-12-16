# Baltic1Storage Port

The nightly batch picks up open baltic1storage port records and carries them into the bordereau extract.
The nightly batch picks up open baltic1storage port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Operations team.
