# Apac1Storage Journal

Underwriting authority limits apply to the apac1storage journal; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the apac1storage journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
