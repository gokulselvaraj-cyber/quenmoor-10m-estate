# Baltic1Hull Port

The nightly batch picks up open baltic1hull port records and carries them into the bordereau extract.
The baltic1hull port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |

Owner: Finance team.
