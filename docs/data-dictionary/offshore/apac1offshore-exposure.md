# Apac1Offshore Exposure

Every change to a apac1offshore exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1offshore exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Operations team.
