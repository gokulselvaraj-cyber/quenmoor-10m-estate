# Apac1Transit Claim

Underwriting authority limits apply to the apac1transit claim; amounts above the limit go to a referral queue.
Every change to a apac1transit claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Underwriting team.
