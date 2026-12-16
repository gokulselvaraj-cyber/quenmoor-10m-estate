# Baltic Cargo Audit

The nightly batch picks up open baltic cargo audit records and carries them into the bordereau extract.
The baltic cargo audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| insured name | str | 60 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
