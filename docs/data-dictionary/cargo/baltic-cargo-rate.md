# Baltic Cargo Rate

Underwriting authority limits apply to the baltic cargo rate; amounts above the limit go to a referral queue.
Every change to a baltic cargo rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
