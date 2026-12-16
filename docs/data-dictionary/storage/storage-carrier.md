# Storage Carrier

Every change to a storage carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open storage carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Finance team.
