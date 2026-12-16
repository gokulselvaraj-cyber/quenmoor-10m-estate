# Baltic Liability Payment

Every change to a baltic liability payment is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic liability payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| container count | int | 5 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Reinsurance team.
