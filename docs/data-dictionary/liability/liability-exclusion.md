# Liability Exclusion

The nightly batch picks up open liability exclusion records and carries them into the bordereau extract.
The nightly batch picks up open liability exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
