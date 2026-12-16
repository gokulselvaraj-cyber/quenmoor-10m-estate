# Gulf1Broker Slip

Finance reconciles the gulf1broker slip totals against the ledger at the end of each period.
Finance reconciles the gulf1broker slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
