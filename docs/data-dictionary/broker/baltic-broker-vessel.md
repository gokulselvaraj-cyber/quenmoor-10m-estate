# Baltic Broker Vessel

Underwriting authority limits apply to the baltic broker vessel; amounts above the limit go to a referral queue.
Every change to a baltic broker vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Finance team.
