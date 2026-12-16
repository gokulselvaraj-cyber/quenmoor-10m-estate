# Gulf1Liability Tariff

Every change to a gulf1liability tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1liability tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 10 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| effective date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
