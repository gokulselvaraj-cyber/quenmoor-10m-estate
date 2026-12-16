# Project Limit

Underwriting authority limits apply to the project limit; amounts above the limit go to a referral queue.
The project limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
