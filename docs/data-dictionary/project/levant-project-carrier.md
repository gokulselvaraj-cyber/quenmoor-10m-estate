# Levant Project Carrier

The nightly batch picks up open levant project carrier records and carries them into the bordereau extract.
The levant project carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |
| created by | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Reinsurance team.
