# Emea2Offshore Exposure

The nightly batch picks up open emea2offshore exposure records and carries them into the bordereau extract.
The emea2offshore exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| container count | int | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Underwriting team.
