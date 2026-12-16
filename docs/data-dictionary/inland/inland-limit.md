# Inland Limit

The nightly batch picks up open inland limit records and carries them into the bordereau extract.
The nightly batch picks up open inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| currency code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
