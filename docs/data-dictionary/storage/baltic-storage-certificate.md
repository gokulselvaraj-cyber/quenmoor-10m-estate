# Baltic Storage Certificate

The baltic storage certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic storage certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Claims team.
