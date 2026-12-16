# Gulf Liability Condition

Underwriting authority limits apply to the gulf liability condition; amounts above the limit go to a referral queue.
Every change to a gulf liability condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| effective date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
