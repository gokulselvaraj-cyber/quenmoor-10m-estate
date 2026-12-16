# Levant Project Warranty

The nightly batch picks up open levant project warranty records and carries them into the bordereau extract.
Finance reconciles the levant project warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Reinsurance team.
