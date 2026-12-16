# Amer Offshore Cession

The amer offshore cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer offshore cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| expiry date | date | 8 |
| status code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| created by | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Operations team.
