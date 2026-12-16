# Gulf Reinsurance Statement

The nightly batch picks up open gulf reinsurance statement records and carries them into the bordereau extract.
Every change to a gulf reinsurance statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Operations team.
