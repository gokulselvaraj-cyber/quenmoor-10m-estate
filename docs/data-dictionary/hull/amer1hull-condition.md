# Amer1Hull Condition

Finance reconciles the amer1hull condition totals against the ledger at the end of each period.
The nightly batch picks up open amer1hull condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Reinsurance team.
