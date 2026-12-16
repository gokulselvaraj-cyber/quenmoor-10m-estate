# Levant Project Incident

The levant project incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant project incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
