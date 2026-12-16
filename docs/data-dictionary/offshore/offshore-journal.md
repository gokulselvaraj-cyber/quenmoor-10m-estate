# Offshore Journal

Underwriting authority limits apply to the offshore journal; amounts above the limit go to a referral queue.
The offshore journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| effective date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Claims team.
