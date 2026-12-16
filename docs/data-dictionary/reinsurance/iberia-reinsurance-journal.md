# Iberia Reinsurance Journal

Underwriting authority limits apply to the iberia reinsurance journal; amounts above the limit go to a referral queue.
The iberia reinsurance journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
