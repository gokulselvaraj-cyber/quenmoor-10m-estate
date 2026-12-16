# Emea Offshore Incident

The nightly batch picks up open emea offshore incident records and carries them into the bordereau extract.
The emea offshore incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| currency code | code | 3 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
