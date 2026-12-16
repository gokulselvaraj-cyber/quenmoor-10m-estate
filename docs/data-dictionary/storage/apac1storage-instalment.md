# Apac1Storage Instalment

The nightly batch picks up open apac1storage instalment records and carries them into the bordereau extract.
The nightly batch picks up open apac1storage instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| priority | int | 3 |
| effective date | date | 8 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
