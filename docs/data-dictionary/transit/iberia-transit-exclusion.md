# Iberia Transit Exclusion

The iberia transit exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia transit exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Finance team.
