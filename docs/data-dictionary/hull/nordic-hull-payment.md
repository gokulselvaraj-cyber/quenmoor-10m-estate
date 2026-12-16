# Nordic Hull Payment

Underwriting authority limits apply to the nordic hull payment; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the nordic hull payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| status code | code | 3 |
| remarks | str | 120 |
| created by | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
