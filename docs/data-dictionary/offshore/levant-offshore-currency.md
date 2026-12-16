# Levant Offshore Currency

The levant offshore currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant offshore currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Underwriting team.
