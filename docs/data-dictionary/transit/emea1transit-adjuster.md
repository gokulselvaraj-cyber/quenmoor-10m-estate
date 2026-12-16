# Emea1Transit Adjuster

Underwriting authority limits apply to the emea1transit adjuster; amounts above the limit go to a referral queue.
Finance reconciles the emea1transit adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
