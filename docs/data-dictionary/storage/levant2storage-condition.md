# Levant2Storage Condition

Underwriting authority limits apply to the levant2storage condition; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2storage condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| container count | int | 5 |
| priority | int | 3 |
| vessel name | str | 40 |

Owner: Operations team.
