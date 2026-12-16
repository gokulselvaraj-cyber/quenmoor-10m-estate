# Emea1Storage Settlement

The emea1storage settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1storage settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| insured name | str | 60 |
| line count | int | 5 |
| status code | code | 3 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Claims team.
