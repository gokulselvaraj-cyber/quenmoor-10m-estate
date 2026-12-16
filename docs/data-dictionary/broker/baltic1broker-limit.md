# Baltic1Broker Limit

Underwriting authority limits apply to the baltic1broker limit; amounts above the limit go to a referral queue.
Every change to a baltic1broker limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| created by | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
