# Emea2Transit Currency

Underwriting authority limits apply to the emea2transit currency; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2transit currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| country code | code | 2 |

Owner: Finance team.
