# Nordic Inland Treaty

Underwriting authority limits apply to the nordic inland treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic inland treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Operations team.
