# Levant2Storage Policy

The levant2storage policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2storage policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Underwriting team.
