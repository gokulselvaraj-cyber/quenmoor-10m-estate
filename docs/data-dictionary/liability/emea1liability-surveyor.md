# Emea1Liability Surveyor

Every change to a emea1liability surveyor is written to the audit table with the user id and a timestamp.
The emea1liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |
| status code | code | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Reinsurance team.
