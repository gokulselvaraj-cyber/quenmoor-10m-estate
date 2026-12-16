# Amer1Storage Peril

Every change to a amer1storage peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Claims team.
