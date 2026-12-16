# Emea2Liability Exposure

The nightly batch picks up open emea2liability exposure records and carries them into the bordereau extract.
The emea2liability exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 16 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
