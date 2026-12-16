# Apac1Cargo Port

The nightly batch picks up open apac1cargo port records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1cargo port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
