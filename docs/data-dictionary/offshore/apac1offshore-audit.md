# Apac1Offshore Audit

The apac1offshore audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1offshore audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
