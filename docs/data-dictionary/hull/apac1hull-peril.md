# Apac1Hull Peril

The apac1hull peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1hull peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Claims team.
