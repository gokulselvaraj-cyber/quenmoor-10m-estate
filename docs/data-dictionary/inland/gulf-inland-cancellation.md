# Gulf Inland Cancellation

Every change to a gulf inland cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf inland cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
