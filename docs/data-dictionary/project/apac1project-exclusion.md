# Apac1Project Exclusion

The apac1project exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| sum insured | dec | 15 |

Owner: Finance team.
