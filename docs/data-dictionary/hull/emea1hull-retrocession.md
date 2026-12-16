# Emea1Hull Retrocession

The emea1hull retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1hull retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
