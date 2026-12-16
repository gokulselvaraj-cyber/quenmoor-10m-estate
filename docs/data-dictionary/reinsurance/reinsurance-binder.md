# Reinsurance Binder

The nightly batch picks up open reinsurance binder records and carries them into the bordereau extract.
Every change to a reinsurance binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Underwriting team.
