# Project Adjuster

Underwriting authority limits apply to the project adjuster; amounts above the limit go to a referral queue.
The nightly batch picks up open project adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
