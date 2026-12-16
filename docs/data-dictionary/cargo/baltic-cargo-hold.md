# Baltic Cargo Hold

The baltic cargo hold is created when the broker binds cover and is closed once the final settlement is posted.
The baltic cargo hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
