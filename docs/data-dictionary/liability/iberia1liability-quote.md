# Iberia1Liability Quote

The iberia1liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1liability quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| insured name | str | 60 |
| expiry date | date | 8 |
| contact email | str | 80 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
