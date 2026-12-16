# Levant2Cargo Depot

The nightly batch picks up open levant2cargo depot records and carries them into the bordereau extract.
The levant2cargo depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
