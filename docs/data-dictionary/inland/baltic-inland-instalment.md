# Baltic Inland Instalment

Every change to a baltic inland instalment is written to the audit table with the user id and a timestamp.
The baltic inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| effective date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Underwriting team.
