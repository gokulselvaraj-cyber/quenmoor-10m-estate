# Levant2Storage Insured

The nightly batch picks up open levant2storage insured records and carries them into the bordereau extract.
Finance reconciles the levant2storage insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Finance team.
