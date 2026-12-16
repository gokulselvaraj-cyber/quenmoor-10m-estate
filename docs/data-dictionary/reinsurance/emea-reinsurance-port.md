# Emea Reinsurance Port

The emea reinsurance port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.
