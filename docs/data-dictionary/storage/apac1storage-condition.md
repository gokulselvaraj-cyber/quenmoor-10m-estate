# Apac1Storage Condition

The nightly batch picks up open apac1storage condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1storage condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Claims team.
