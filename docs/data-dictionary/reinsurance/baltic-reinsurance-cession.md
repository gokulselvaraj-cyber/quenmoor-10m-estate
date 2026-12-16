# Baltic Reinsurance Cession

Every change to a baltic reinsurance cession is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic reinsurance cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 12 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Claims team.
