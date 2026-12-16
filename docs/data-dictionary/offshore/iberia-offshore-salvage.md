# Iberia Offshore Salvage

The iberia offshore salvage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia offshore salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
