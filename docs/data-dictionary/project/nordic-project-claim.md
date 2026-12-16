# Nordic Project Claim

Underwriting authority limits apply to the nordic project claim; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic project claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Underwriting team.
