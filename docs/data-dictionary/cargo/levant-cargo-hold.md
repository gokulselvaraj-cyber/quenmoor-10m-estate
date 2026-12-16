# Levant Cargo Hold

The nightly batch picks up open levant cargo hold records and carries them into the bordereau extract.
Finance reconciles the levant cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 10 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Reinsurance team.
