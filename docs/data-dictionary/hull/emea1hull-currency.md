# Emea1Hull Currency

Finance reconciles the emea1hull currency totals against the ledger at the end of each period.
The nightly batch picks up open emea1hull currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| created by | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
