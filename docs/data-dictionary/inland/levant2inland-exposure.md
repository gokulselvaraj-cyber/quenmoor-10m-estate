# Levant2Inland Exposure

Every change to a levant2inland exposure is written to the audit table with the user id and a timestamp.
Every change to a levant2inland exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
