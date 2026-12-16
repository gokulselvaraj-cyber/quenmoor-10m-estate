# Baltic Inland Incident

Every change to a baltic inland incident is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic inland incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| country code | code | 2 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.
