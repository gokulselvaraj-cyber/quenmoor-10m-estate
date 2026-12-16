# Emea1Project Rate

The nightly batch picks up open emea1project rate records and carries them into the bordereau extract.
The emea1project rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| created by | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| priority | int | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| expiry date | date | 8 |

Owner: Operations team.
