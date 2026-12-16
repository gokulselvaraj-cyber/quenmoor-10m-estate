# Iberia1Transit Salvage

The nightly batch picks up open iberia1transit salvage records and carries them into the bordereau extract.
The iberia1transit salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| port of loading | str | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Claims team.
