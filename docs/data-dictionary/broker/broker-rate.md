# Broker Rate

The broker rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open broker rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Finance team.
