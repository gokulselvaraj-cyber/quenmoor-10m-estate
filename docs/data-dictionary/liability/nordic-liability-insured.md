# Nordic Liability Insured

The nightly batch picks up open nordic liability insured records and carries them into the bordereau extract.
Finance reconciles the nordic liability insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| country code | code | 2 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
