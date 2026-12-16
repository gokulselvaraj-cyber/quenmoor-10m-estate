# Apac Reinsurance Surveyor

Underwriting authority limits apply to the apac reinsurance surveyor; amounts above the limit go to a referral queue.
Finance reconciles the apac reinsurance surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| country code | code | 2 |
| vessel name | str | 40 |
| priority | int | 3 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Reinsurance team.
