# Nordic1Project Voyage

The nightly batch picks up open nordic1project voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1project voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Reinsurance team.
