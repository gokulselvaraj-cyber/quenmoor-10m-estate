# Amer Fleet Hold

The nightly batch picks up open amer fleet hold records and carries them into the bordereau extract.
Finance reconciles the amer fleet hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| voyage ref | str | 16 |
| status code | code | 3 |
| expiry date | date | 8 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
