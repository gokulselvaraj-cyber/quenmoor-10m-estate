# Amer1Broker Manifest

The amer1broker manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1broker manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |
| created by | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Operations team.
