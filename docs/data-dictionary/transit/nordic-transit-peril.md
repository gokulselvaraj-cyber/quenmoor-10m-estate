# Nordic Transit Peril

Underwriting authority limits apply to the nordic transit peril; amounts above the limit go to a referral queue.
Finance reconciles the nordic transit peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Claims team.
