# Apac Reinsurance Payment

Finance reconciles the apac reinsurance payment totals against the ledger at the end of each period.
The nightly batch picks up open apac reinsurance payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| container count | int | 5 |
| priority | int | 3 |
| port of loading | str | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Operations team.
