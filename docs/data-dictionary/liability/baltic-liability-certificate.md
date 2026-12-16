# Baltic Liability Certificate

Every change to a baltic liability certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic liability certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| remarks | str | 120 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
