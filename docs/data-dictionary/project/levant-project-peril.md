# Levant Project Peril

The levant project peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant project peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
