# Apac1Offshore Route

The nightly batch picks up open apac1offshore route records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1offshore route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
