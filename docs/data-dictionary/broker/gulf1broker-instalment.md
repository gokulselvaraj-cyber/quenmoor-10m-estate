# Gulf1Broker Instalment

The gulf1broker instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1broker instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| lien flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
