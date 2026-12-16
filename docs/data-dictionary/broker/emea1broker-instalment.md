# Emea1Broker Instalment

Underwriting authority limits apply to the emea1broker instalment; amounts above the limit go to a referral queue.
Every change to a emea1broker instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Reinsurance team.
