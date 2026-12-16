# Nordic1Offshore Settlement

The nightly batch picks up open nordic1offshore settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1offshore settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
