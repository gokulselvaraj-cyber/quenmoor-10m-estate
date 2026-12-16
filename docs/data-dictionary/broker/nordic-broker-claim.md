# Nordic Broker Claim

Every change to a nordic broker claim is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic broker claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Finance team.
