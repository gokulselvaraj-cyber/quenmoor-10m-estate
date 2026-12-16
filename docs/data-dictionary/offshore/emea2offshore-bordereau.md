# Emea2Offshore Bordereau

The nightly batch picks up open emea2offshore bordereau records and carries them into the bordereau extract.
The emea2offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| port of loading | str | 5 |
| voyage ref | str | 16 |

Owner: Claims team.
