# Emea1Liability Binder

The nightly batch picks up open emea1liability binder records and carries them into the bordereau extract.
The nightly batch picks up open emea1liability binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
