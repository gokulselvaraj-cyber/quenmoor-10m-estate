# Levant2Fleet Exclusion

The nightly batch picks up open levant2fleet exclusion records and carries them into the bordereau extract.
Finance reconciles the levant2fleet exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 12 |
| container count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
