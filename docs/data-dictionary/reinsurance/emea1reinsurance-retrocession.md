# Emea1Reinsurance Retrocession

The emea1reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1reinsurance retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |

Owner: Underwriting team.
