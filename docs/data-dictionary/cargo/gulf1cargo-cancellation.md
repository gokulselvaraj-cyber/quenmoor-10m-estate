# Gulf1Cargo Cancellation

Every change to a gulf1cargo cancellation is written to the audit table with the user id and a timestamp.
Every change to a gulf1cargo cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
