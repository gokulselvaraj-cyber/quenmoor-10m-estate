# Emea2Transit Referral

Finance reconciles the emea2transit referral totals against the ledger at the end of each period.
The nightly batch picks up open emea2transit referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| peril code | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| status code | code | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Finance team.
