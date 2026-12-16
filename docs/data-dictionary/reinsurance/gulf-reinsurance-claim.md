# Gulf Reinsurance Claim

Every change to a gulf reinsurance claim is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf reinsurance claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| peril code | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
