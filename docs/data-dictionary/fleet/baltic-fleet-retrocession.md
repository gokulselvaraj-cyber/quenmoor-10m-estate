# Baltic Fleet Retrocession

Every change to a baltic fleet retrocession is written to the audit table with the user id and a timestamp.
The baltic fleet retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
