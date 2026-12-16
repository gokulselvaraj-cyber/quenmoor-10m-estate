# Baltic Liability Voyage

Every change to a baltic liability voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic liability voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| container count | int | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Finance team.
