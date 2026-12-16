# Nordic Liability Referral

The nordic liability referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic liability referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Reinsurance team.
