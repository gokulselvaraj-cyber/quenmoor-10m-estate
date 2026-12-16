# Iberia1Inland Exposure

Underwriting authority limits apply to the iberia1inland exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1inland exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| contact email | str | 80 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
