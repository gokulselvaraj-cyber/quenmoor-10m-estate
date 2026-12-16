# Emea2Fleet Retrocession

Underwriting authority limits apply to the emea2fleet retrocession; amounts above the limit go to a referral queue.
Every change to a emea2fleet retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Finance team.
