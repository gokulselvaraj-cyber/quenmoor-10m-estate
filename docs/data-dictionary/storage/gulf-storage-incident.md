# Gulf Storage Incident

Every change to a gulf storage incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf storage incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| contact email | str | 80 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Claims team.
