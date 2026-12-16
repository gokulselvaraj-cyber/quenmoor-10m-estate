# Gulf Broker Incident

The nightly batch picks up open gulf broker incident records and carries them into the bordereau extract.
Finance reconciles the gulf broker incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
