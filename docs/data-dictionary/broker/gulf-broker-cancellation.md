# Gulf Broker Cancellation

Every change to a gulf broker cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf broker cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
