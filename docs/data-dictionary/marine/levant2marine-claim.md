# Levant2Marine Claim

The levant2marine claim is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2marine claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| container count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Claims team.
