# Baltic Offshore Peril

Finance reconciles the baltic offshore peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic offshore peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| country code | code | 2 |
| peril code | code | 4 |
| created by | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| vessel name | str | 40 |
| effective date | date | 8 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Operations team.
