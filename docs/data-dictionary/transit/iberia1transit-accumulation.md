# Iberia1Transit Accumulation

The nightly batch picks up open iberia1transit accumulation records and carries them into the bordereau extract.
The iberia1transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
