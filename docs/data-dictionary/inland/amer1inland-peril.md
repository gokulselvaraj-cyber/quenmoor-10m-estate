# Amer1Inland Peril

The amer1inland peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1inland peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Claims team.
