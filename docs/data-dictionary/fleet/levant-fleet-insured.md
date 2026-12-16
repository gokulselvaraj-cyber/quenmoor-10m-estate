# Levant Fleet Insured

The levant fleet insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Finance team.
