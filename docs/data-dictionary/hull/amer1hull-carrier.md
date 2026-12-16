# Amer1Hull Carrier

The nightly batch picks up open amer1hull carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Finance team.
