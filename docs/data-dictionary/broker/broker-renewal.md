# Broker Renewal

Underwriting authority limits apply to the broker renewal; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the broker renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Reinsurance team.
