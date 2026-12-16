# Apac1Project Insured

Underwriting authority limits apply to the apac1project insured; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1project insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
