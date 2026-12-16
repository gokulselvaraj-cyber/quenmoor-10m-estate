# Levant Broker Referral

Every change to a levant broker referral is written to the audit table with the user id and a timestamp.
The levant broker referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
