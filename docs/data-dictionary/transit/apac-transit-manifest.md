# Apac Transit Manifest

The nightly batch picks up open apac transit manifest records and carries them into the bordereau extract.
Finance reconciles the apac transit manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Underwriting team.
