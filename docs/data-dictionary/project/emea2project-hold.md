# Emea2Project Hold

The nightly batch picks up open emea2project hold records and carries them into the bordereau extract.
Finance reconciles the emea2project hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Underwriting team.
