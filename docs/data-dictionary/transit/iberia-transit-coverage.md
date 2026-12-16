# Iberia Transit Coverage

Underwriting authority limits apply to the iberia transit coverage; amounts above the limit go to a referral queue.
Every change to a iberia transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| broker ref | str | 14 |
| created by | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |

Owner: Underwriting team.
