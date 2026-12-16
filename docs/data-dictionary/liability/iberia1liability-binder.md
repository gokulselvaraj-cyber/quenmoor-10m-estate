# Iberia1Liability Binder

The iberia1liability binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1liability binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
