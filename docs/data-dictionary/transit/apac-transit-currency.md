# Apac Transit Currency

Every change to a apac transit currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac transit currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Reinsurance team.
