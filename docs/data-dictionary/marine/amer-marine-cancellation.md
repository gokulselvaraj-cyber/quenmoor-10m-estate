# Amer Marine Cancellation

The amer marine cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
