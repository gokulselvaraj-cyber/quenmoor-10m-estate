# Emea2Marine Payment

Finance reconciles the emea2marine payment totals against the ledger at the end of each period.
Every change to a emea2marine payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
