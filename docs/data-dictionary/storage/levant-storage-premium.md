# Levant Storage Premium

The nightly batch picks up open levant storage premium records and carries them into the bordereau extract.
The levant storage premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
