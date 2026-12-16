# Amer1Cargo Coverage

The nightly batch picks up open amer1cargo coverage records and carries them into the bordereau extract.
Every change to a amer1cargo coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
