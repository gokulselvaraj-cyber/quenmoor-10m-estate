# Levant Broker Excess

Every change to a levant broker excess is written to the audit table with the user id and a timestamp.
The levant broker excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| created by | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
