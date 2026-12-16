# Nordic Broker Manifest

The nightly batch picks up open nordic broker manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic broker manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Reinsurance team.
