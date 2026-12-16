# Gulf Fleet Tariff

Every change to a gulf fleet tariff is written to the audit table with the user id and a timestamp.
The gulf fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| created by | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Claims team.
