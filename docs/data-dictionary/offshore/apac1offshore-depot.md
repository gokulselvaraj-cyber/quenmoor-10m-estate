# Apac1Offshore Depot

The apac1offshore depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1offshore depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
