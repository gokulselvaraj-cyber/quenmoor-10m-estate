# Gulf Project Exposure

Underwriting authority limits apply to the gulf project exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf project exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| net amount | dec | 15 |

Owner: Finance team.
