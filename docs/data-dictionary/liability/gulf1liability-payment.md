# Gulf1Liability Payment

The gulf1liability payment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1liability payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 16 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Claims team.
