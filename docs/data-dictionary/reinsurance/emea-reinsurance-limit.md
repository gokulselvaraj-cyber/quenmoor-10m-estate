# Emea Reinsurance Limit

The emea reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea reinsurance limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
