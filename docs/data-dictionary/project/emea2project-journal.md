# Emea2Project Journal

The nightly batch picks up open emea2project journal records and carries them into the bordereau extract.
Finance reconciles the emea2project journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Underwriting team.
