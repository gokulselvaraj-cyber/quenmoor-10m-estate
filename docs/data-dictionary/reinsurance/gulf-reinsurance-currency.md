# Gulf Reinsurance Currency

Every change to a gulf reinsurance currency is written to the audit table with the user id and a timestamp.
Every change to a gulf reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| currency code | code | 3 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
