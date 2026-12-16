# Amer1Storage Exclusion

The amer1storage exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1storage exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Claims team.
