# Baltic Inland Voyage

Every change to a baltic inland voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic inland voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| line count | int | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| status code | code | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
