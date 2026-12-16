# Baltic Inland Peril

Finance reconciles the baltic inland peril totals against the ledger at the end of each period.
The nightly batch picks up open baltic inland peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| effective date | date | 8 |
| cargo class | code | 4 |
| country code | code | 2 |

Owner: Reinsurance team.
