# Iberia1Inland Adjuster

The nightly batch picks up open iberia1inland adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1inland adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| broker ref | str | 14 |
| contact email | str | 80 |
| status code | code | 3 |
| country code | code | 2 |
| created by | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| expiry date | date | 8 |

Owner: Underwriting team.
