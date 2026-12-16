# Iberia Storage Excess

The nightly batch picks up open iberia storage excess records and carries them into the bordereau extract.
The nightly batch picks up open iberia storage excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
