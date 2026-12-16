# Emea Reinsurance Peril

Underwriting authority limits apply to the emea reinsurance peril; amounts above the limit go to a referral queue.
Every change to a emea reinsurance peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 10 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| created by | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
