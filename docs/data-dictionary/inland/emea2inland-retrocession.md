# Emea2Inland Retrocession

The emea2inland retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2inland retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Reinsurance team.
