# Amer Reinsurance Surveyor

The nightly batch picks up open amer reinsurance surveyor records and carries them into the bordereau extract.
The amer reinsurance surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| priority | int | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
