# Apac1Project Bordereau

Underwriting authority limits apply to the apac1project bordereau; amounts above the limit go to a referral queue.
The apac1project bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
