# Amer1Broker Cancellation

Every change to a amer1broker cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1broker cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
