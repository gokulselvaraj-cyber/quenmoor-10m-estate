# Amer Storage Audit

The nightly batch picks up open amer storage audit records and carries them into the bordereau extract.
Every change to a amer storage audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
