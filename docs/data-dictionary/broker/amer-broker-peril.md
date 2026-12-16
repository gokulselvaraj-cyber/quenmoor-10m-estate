# Amer Broker Peril

The amer broker peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer broker peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| port of loading | str | 5 |
| contact email | str | 80 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
