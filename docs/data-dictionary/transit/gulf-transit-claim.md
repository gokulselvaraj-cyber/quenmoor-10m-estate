# Gulf Transit Claim

Every change to a gulf transit claim is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf transit claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| currency code | code | 3 |

Owner: Reinsurance team.
