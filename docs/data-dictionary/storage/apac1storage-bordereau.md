# Apac1Storage Bordereau

Finance reconciles the apac1storage bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1storage bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Reinsurance team.
