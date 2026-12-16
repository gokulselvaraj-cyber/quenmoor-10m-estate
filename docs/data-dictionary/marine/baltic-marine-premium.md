# Baltic Marine Premium

The nightly batch picks up open baltic marine premium records and carries them into the bordereau extract.
The baltic marine premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Claims team.
