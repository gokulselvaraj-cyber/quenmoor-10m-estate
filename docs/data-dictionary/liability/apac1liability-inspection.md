# Apac1Liability Inspection

Every change to a apac1liability inspection is written to the audit table with the user id and a timestamp.
The apac1liability inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| expiry date | date | 8 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
