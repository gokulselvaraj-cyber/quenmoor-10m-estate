# Nordic Hull Incident

Every change to a nordic hull incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic hull incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| country code | code | 2 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Finance team.
