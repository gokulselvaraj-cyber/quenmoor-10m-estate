# Iberia1Broker Deductible

The nightly batch picks up open iberia1broker deductible records and carries them into the bordereau extract.
The nightly batch picks up open iberia1broker deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| created by | str | 12 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
