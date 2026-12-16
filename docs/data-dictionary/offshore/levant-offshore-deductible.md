# Levant Offshore Deductible

The nightly batch picks up open levant offshore deductible records and carries them into the bordereau extract.
Finance reconciles the levant offshore deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
