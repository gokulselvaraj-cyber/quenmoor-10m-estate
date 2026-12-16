# Gulf Cargo Tariff

Underwriting authority limits apply to the gulf cargo tariff; amounts above the limit go to a referral queue.
Every change to a gulf cargo tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
