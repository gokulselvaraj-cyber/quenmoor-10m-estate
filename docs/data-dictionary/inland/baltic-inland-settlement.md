# Baltic Inland Settlement

Underwriting authority limits apply to the baltic inland settlement; amounts above the limit go to a referral queue.
Every change to a baltic inland settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Reinsurance team.
