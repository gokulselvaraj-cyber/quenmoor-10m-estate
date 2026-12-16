# Emea2Hull Incident

The nightly batch picks up open emea2hull incident records and carries them into the bordereau extract.
Finance reconciles the emea2hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.
