# Iberia Transit Incident

Underwriting authority limits apply to the iberia transit incident; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia transit incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |
| voyage ref | str | 16 |
| created by | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Claims team.
