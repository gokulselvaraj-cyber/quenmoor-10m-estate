# Emea2Marine Surveyor

The emea2marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2marine surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Reinsurance team.
