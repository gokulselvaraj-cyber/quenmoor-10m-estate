# Emea1Liability Premium

Every change to a emea1liability premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1liability premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
