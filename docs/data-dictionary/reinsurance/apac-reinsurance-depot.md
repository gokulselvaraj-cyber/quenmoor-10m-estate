# Apac Reinsurance Depot

The nightly batch picks up open apac reinsurance depot records and carries them into the bordereau extract.
Finance reconciles the apac reinsurance depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Underwriting team.
