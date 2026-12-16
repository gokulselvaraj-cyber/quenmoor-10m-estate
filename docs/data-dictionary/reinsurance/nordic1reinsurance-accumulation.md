# Nordic1Reinsurance Accumulation

The nightly batch picks up open nordic1reinsurance accumulation records and carries them into the bordereau extract.
Every change to a nordic1reinsurance accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Claims team.
