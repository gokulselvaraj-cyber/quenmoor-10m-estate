# Emea2Inland Hold

Underwriting authority limits apply to the emea2inland hold; amounts above the limit go to a referral queue.
Finance reconciles the emea2inland hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Claims team.
