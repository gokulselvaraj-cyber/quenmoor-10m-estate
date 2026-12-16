# Amer Cargo Quote

The nightly batch picks up open amer cargo quote records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer cargo quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| broker ref | str | 14 |
| country code | code | 2 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
