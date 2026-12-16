# Baltic1Fleet Payment

The baltic1fleet payment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1fleet payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| port of loading | str | 5 |
| priority | int | 3 |
| line count | int | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
