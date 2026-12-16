# Levant Hull Carrier

The nightly batch picks up open levant hull carrier records and carries them into the bordereau extract.
The nightly batch picks up open levant hull carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cargo class | code | 4 |

Owner: Operations team.
