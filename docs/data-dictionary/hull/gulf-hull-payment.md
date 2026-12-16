# Gulf Hull Payment

The nightly batch picks up open gulf hull payment records and carries them into the bordereau extract.
Finance reconciles the gulf hull payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| country code | code | 2 |
| container count | int | 5 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Operations team.
