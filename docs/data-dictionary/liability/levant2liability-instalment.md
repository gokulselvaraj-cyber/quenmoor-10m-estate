# Levant2Liability Instalment

The levant2liability instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2liability instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| insured name | str | 60 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
