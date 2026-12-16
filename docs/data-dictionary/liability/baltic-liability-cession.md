# Baltic Liability Cession

Finance reconciles the baltic liability cession totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic liability cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| priority | int | 3 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
