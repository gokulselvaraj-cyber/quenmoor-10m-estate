# Levant Reinsurance Cession

The nightly batch picks up open levant reinsurance cession records and carries them into the bordereau extract.
The levant reinsurance cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
