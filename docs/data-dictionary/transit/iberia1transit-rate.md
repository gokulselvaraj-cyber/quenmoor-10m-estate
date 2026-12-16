# Iberia1Transit Rate

The iberia1transit rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1transit rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| line count | int | 5 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
