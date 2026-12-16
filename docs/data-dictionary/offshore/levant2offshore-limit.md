# Levant2Offshore Limit

The levant2offshore limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2offshore limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| line count | int | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Operations team.
