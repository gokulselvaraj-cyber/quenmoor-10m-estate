# Emea1Hull Payment

Underwriting authority limits apply to the emea1hull payment; amounts above the limit go to a referral queue.
Every change to a emea1hull payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| created by | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Operations team.
