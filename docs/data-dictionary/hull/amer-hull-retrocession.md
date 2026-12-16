# Amer Hull Retrocession

The nightly batch picks up open amer hull retrocession records and carries them into the bordereau extract.
The amer hull retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| status code | code | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| country code | code | 2 |
| expiry date | date | 8 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Claims team.
