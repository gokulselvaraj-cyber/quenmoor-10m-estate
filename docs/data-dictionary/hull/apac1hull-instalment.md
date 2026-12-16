# Apac1Hull Instalment

The apac1hull instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1hull instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 10 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
