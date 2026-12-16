# Levant2Project Instalment

The nightly batch picks up open levant2project instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2project instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| settlement date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| status code | code | 3 |
| priority | int | 3 |

Owner: Underwriting team.
