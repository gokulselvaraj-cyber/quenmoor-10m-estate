# Iberia Liability Policy

Underwriting authority limits apply to the iberia liability policy; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia liability policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| line count | int | 5 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Underwriting team.
