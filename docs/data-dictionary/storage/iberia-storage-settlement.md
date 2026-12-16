# Iberia Storage Settlement

Every change to a iberia storage settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia storage settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
