# Iberia1Reinsurance Deductible

Every change to a iberia1reinsurance deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1reinsurance deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| broker ref | str | 14 |

Owner: Finance team.
