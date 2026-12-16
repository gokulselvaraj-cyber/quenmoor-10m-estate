# Nordic Liability Treaty

The nightly batch picks up open nordic liability treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic liability treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Finance team.
