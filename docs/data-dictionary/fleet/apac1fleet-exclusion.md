# Apac1Fleet Exclusion

The nightly batch picks up open apac1fleet exclusion records and carries them into the bordereau extract.
Finance reconciles the apac1fleet exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| country code | code | 2 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
