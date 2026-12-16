# Emea2Liability Audit

The emea2liability audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2liability audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Finance team.
