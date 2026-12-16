# Apac Inland Settlement

The nightly batch picks up open apac inland settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac inland settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| country code | code | 2 |
| contact email | str | 80 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Underwriting team.
