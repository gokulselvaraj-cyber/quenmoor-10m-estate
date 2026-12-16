# Apac Cargo Excess

Underwriting authority limits apply to the apac cargo excess; amounts above the limit go to a referral queue.
The nightly batch picks up open apac cargo excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
