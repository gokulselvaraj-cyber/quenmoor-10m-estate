# Amer Offshore Hold

The nightly batch picks up open amer offshore hold records and carries them into the bordereau extract.
The amer offshore hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| status code | code | 3 |
| vessel name | str | 40 |
| line count | int | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
