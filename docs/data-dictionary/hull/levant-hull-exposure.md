# Levant Hull Exposure

The nightly batch picks up open levant hull exposure records and carries them into the bordereau extract.
Every change to a levant hull exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
