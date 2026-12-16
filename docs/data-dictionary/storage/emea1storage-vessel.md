# Emea1Storage Vessel

The emea1storage vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1storage vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| priority | int | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |

Owner: Finance team.
