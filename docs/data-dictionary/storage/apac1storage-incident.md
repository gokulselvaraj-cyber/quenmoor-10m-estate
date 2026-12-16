# Apac1Storage Incident

The nightly batch picks up open apac1storage incident records and carries them into the bordereau extract.
The apac1storage incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| priority | int | 3 |
| currency code | code | 3 |
| container count | int | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| quantity | int | 9 |

Owner: Underwriting team.
