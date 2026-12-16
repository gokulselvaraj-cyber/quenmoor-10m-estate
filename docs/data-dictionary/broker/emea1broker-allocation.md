# Emea1Broker Allocation

The emea1broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| line count | int | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
