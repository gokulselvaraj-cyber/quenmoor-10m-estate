# Amer Reinsurance Slip

Every change to a amer reinsurance slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer reinsurance slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Finance team.
