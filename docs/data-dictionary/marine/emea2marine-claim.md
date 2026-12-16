# Emea2Marine Claim

The emea2marine claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2marine claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |
| net amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
