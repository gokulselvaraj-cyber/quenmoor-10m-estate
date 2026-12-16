# Iberia Hull Insured

The nightly batch picks up open iberia hull insured records and carries them into the bordereau extract.
The iberia hull insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Operations team.
