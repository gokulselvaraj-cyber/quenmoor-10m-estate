# Emea Broker Slip

Underwriting authority limits apply to the emea broker slip; amounts above the limit go to a referral queue.
Every change to a emea broker slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| peril code | code | 4 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Operations team.
