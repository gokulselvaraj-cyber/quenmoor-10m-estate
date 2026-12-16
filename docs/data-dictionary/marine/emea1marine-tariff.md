# Emea1Marine Tariff

The nightly batch picks up open emea1marine tariff records and carries them into the bordereau extract.
The emea1marine tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| expiry date | date | 8 |
| insured name | str | 60 |
| peril code | code | 4 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
