# Emea2Inland Slip

Underwriting authority limits apply to the emea2inland slip; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2inland slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| expiry date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
