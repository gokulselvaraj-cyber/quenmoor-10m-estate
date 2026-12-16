# Emea2Marine Condition

The emea2marine condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2marine condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
