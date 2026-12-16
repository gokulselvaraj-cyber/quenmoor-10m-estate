# Levant2Storage Limit

The levant2storage limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Operations team.
