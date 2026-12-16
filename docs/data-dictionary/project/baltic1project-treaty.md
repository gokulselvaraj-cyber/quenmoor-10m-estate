# Baltic1Project Treaty

The nightly batch picks up open baltic1project treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1project treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Underwriting team.
