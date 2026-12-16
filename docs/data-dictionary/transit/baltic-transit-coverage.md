# Baltic Transit Coverage

Underwriting authority limits apply to the baltic transit coverage; amounts above the limit go to a referral queue.
Every change to a baltic transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
