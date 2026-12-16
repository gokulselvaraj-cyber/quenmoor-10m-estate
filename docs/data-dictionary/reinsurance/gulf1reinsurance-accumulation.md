# Gulf1Reinsurance Accumulation

Every change to a gulf1reinsurance accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1reinsurance accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Finance team.
