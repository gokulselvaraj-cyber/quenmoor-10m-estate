# Amer Broker Premium

The nightly batch picks up open amer broker premium records and carries them into the bordereau extract.
Every change to a amer broker premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
