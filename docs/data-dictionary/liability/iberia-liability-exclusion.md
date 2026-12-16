# Iberia Liability Exclusion

The nightly batch picks up open iberia liability exclusion records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| port of loading | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Operations team.
