# Liability Insured

The liability insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open liability insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| currency code | code | 3 |

Owner: Claims team.
