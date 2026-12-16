# Iberia Marine Premium

Every change to a iberia marine premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
