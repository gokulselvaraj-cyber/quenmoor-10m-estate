# Apac1Transit Vessel

Underwriting authority limits apply to the apac1transit vessel; amounts above the limit go to a referral queue.
Every change to a apac1transit vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 10 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
