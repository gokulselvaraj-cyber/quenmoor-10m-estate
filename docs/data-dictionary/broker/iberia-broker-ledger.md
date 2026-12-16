# Iberia Broker Ledger

The nightly batch picks up open iberia broker ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| contact email | str | 80 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| vessel name | str | 40 |
| container count | int | 5 |

Owner: Operations team.
