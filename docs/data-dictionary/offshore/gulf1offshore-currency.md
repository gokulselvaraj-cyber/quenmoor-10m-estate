# Gulf1Offshore Currency

The gulf1offshore currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1offshore currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
