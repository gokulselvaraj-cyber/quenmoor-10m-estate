# Levant Offshore Tariff

The levant offshore tariff is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant offshore tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| country code | code | 2 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
