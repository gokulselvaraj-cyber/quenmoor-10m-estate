# Levant2Marine Bordereau

Every change to a levant2marine bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2marine bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 10 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| line count | int | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Operations team.
