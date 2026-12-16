# Gulf1Marine Exposure

Finance reconciles the gulf1marine exposure totals against the ledger at the end of each period.
The nightly batch picks up open gulf1marine exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| priority | int | 3 |
| container count | int | 5 |
| created by | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Claims team.
