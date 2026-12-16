# Emea Liability Clause

Underwriting authority limits apply to the emea liability clause; amounts above the limit go to a referral queue.
The nightly batch picks up open emea liability clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| status code | code | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
