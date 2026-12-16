# Amer1Broker Allocation

The amer1broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| line count | int | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Operations team.
