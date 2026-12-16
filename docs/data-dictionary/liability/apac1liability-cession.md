# Apac1Liability Cession

Every change to a apac1liability cession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1liability cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| insured name | str | 60 |
| container count | int | 5 |
| country code | code | 2 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
