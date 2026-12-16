# Baltic Marine Lineslip

Every change to a baltic marine lineslip is written to the audit table with the user id and a timestamp.
The baltic marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
