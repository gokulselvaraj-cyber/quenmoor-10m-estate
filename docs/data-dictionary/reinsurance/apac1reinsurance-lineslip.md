# Apac1Reinsurance Lineslip

The nightly batch picks up open apac1reinsurance lineslip records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1reinsurance lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 10 |
| tax amount | dec | 13 |
| country code | code | 2 |
| remarks | str | 120 |
| container count | int | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Underwriting team.
