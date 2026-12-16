# Iberia1Liability Statement

The nightly batch picks up open iberia1liability statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| created by | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Claims team.
