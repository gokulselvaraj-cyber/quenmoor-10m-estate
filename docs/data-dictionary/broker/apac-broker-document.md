# Apac Broker Document

Underwriting authority limits apply to the apac broker document; amounts above the limit go to a referral queue.
The nightly batch picks up open apac broker document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| net amount | dec | 15 |

Owner: Underwriting team.
