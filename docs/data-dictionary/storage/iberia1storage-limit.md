# Iberia1Storage Limit

The iberia1storage limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Claims team.
