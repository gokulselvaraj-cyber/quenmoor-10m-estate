# Nordic Fleet Statement

Finance reconciles the nordic fleet statement totals against the ledger at the end of each period.
The nightly batch picks up open nordic fleet statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Claims team.
