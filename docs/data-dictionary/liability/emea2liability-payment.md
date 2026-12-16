# Emea2Liability Payment

Every change to a emea2liability payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2liability payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
