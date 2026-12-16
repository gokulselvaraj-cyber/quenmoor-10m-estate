# Apac1Project Recovery

The nightly batch picks up open apac1project recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1project recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
