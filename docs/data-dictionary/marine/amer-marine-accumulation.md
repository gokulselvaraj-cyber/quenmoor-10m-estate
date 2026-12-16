# Amer Marine Accumulation

The amer marine accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| country code | code | 2 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Finance team.
