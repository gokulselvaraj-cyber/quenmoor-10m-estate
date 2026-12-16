# Iberia Fleet Audit

The nightly batch picks up open iberia fleet audit records and carries them into the bordereau extract.
The nightly batch picks up open iberia fleet audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| created ts | ts | 26 |
| currency code | code | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
