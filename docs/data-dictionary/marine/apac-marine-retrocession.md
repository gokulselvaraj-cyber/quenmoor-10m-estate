# Apac Marine Retrocession

Underwriting authority limits apply to the apac marine retrocession; amounts above the limit go to a referral queue.
The apac marine retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |
| insured name | str | 60 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Claims team.
