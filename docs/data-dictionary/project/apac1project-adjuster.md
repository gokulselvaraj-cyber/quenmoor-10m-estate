# Apac1Project Adjuster

The apac1project adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1project adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
