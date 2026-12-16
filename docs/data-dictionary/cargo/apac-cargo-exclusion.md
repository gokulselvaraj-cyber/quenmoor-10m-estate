# Apac Cargo Exclusion

The apac cargo exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The apac cargo exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Finance team.
