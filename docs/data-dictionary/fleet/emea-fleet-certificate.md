# Emea Fleet Certificate

The nightly batch picks up open emea fleet certificate records and carries them into the bordereau extract.
The emea fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| insured name | str | 60 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Finance team.
