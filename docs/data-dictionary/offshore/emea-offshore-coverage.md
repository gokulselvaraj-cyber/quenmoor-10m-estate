# Emea Offshore Coverage

The emea offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea offshore coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |
| port of discharge | str | 5 |

Owner: Finance team.
