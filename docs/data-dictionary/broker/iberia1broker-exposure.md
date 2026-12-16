# Iberia1Broker Exposure

The nightly batch picks up open iberia1broker exposure records and carries them into the bordereau extract.
The nightly batch picks up open iberia1broker exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| line count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| created by | str | 12 |

Owner: Operations team.
