# Levant Fleet Surveyor

The levant fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The levant fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| created by | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| peril code | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Claims team.
