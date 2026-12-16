# Apac1Marine Document

The nightly batch picks up open apac1marine document records and carries them into the bordereau extract.
The apac1marine document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 10 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Claims team.
