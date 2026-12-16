# Nordic Liability Vessel

The nordic liability vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic liability vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 16 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
