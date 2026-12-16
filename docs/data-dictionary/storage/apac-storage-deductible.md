# Apac Storage Deductible

Underwriting authority limits apply to the apac storage deductible; amounts above the limit go to a referral queue.
The apac storage deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |
| expiry date | date | 8 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Operations team.
