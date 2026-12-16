# Amer Fleet Slip

The amer fleet slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer fleet slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Claims team.
