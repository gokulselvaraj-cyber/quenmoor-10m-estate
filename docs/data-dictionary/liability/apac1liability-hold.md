# Apac1Liability Hold

Finance reconciles the apac1liability hold totals against the ledger at the end of each period.
The nightly batch picks up open apac1liability hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| priority | int | 3 |
| lien flag | bool | 1 |

Owner: Operations team.
