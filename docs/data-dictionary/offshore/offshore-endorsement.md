# Offshore Endorsement

Every change to a offshore endorsement is written to the audit table with the user id and a timestamp.
The offshore endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| cargo class | code | 4 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
