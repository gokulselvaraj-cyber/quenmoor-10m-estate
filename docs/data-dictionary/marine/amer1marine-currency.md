# Amer1Marine Currency

The nightly batch picks up open amer1marine currency records and carries them into the bordereau extract.
The amer1marine currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| priority | int | 3 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Reinsurance team.
