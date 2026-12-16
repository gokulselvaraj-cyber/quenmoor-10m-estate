# Emea1Reinsurance Lineslip

The emea1reinsurance lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1reinsurance lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Underwriting team.
