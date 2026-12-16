# Gulf Broker Surveyor

Every change to a gulf broker surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf broker surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Operations team.
