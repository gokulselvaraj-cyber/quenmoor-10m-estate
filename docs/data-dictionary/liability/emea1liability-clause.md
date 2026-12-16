# Emea1Liability Clause

Underwriting authority limits apply to the emea1liability clause; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1liability clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 10 |
| line count | int | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| currency code | code | 3 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| port of loading | str | 5 |

Owner: Operations team.
