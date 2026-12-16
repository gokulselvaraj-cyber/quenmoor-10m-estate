# Nordic Liability Salvage

Underwriting authority limits apply to the nordic liability salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic liability salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Finance team.
