# Emea Project Carrier

The nightly batch picks up open emea project carrier records and carries them into the bordereau extract.
Finance reconciles the emea project carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
