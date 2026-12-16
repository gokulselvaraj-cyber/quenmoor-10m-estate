# Levant2Liability Binder

The nightly batch picks up open levant2liability binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2liability binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 10 |
| created ts | ts | 26 |
| status code | code | 3 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
