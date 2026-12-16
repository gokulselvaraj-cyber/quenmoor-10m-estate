# Apac1Transit Adjuster

Underwriting authority limits apply to the apac1transit adjuster; amounts above the limit go to a referral queue.
Finance reconciles the apac1transit adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
