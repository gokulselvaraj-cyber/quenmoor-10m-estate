# Nordic1Inland Excess

Underwriting authority limits apply to the nordic1inland excess; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1inland excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
