# Nordic Marine Cancellation

Underwriting authority limits apply to the nordic marine cancellation; amounts above the limit go to a referral queue.
Every change to a nordic marine cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Claims team.
