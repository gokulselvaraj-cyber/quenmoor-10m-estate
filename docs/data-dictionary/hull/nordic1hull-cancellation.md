# Nordic1Hull Cancellation

Underwriting authority limits apply to the nordic1hull cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1hull cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.
